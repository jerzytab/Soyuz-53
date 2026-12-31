#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <time.h>
#include <list>
#include <math.h>
#include <stdlib.h>
#include <string>
#include <functional>

#include "headers/MainMenu.h"
#include "headers/Main.h"
#include "headers/Soviet.h"
#include "headers/Effects.h"
#include "headers/Sounds.h"
#include "headers/Dispatch.h"
#include "headers/Board.h"
#include "headers/Intro.h"
#include "headers/Player.h"
#include "headers/Collider.h"
#include "headers/Bullet.h"
#include "headers/Asteroid.h"
#include "headers/Leaderboard.h"
#include "headers/Settings.h"

using namespace std;
using namespace sf;

const Time SHOT_DELAY = milliseconds(150);
const Time SHIELD_TIME = seconds(1); // nietykalnosc na starcie i po zderzeniu
const int FULL_HULL = 100; // stan statku w procentach
const int LARGE_DAMAGE = 35;
const int SMALL_DAMAGE = 15;
const int PLAYER_RADIUS = 20;
const int LARGE_RADIUS = 25;
const int SMALL_RADIUS = 15;
// Liczby dla planszy szerokosci MIN_W; na szerszej jest proporcjonalnie wiecej asteroid
const int START_ASTEROIDS = 5;
const int SPAWN_EVERY = 150; // srednio co tyle klatek nowa asteroida
const int PRAISE_EVERY = 100; // co tyle punktow pochwala z centrum

// Widok width x height na srodku ekranu; przy innych proporcjach zostaja pasy po bokach
View fitView(Vector2u size, float viewWidth, float viewHeight)
{
    View view(FloatRect(0, 0, viewWidth, viewHeight));
    float screenRatio = float(size.x) / size.y;
    float gameRatio = viewWidth / viewHeight;
    float width = 1, height = 1;

    if (screenRatio > gameRatio) width = gameRatio / screenRatio;
    else height = screenRatio / gameRatio;

    view.setViewport(FloatRect((1 - width) / 2, (1 - height) / 2, width, height));
    return view;
}

// Menu i ekrany maja wysokosc 720 i szerokosc dopasowana do monitora, co najmniej 960
View menuView(Vector2u size)
{
    return fitView(size, max(960.f, 720.f * size.x / size.y), 720);
}

void playIntro(RenderWindow &window, const Font &font, Sounds &sounds, const Film &film, bool story)
{
    static bool storyShown = false; // historia raz na uruchomienie, odliczanie zawsze

    sounds.projector.play();
    bool playNow = story && !storyShown;
    bool skipped = playNow && !playStory(window, font, sounds, film);
    storyShown = storyShown || playNow;
    if (!skipped)
        playCountdown(window, font, sounds, film);
    sounds.projector.stop();
}

void playGame(RenderWindow &window, Sounds &sounds, const Settings &settings)
{
    const View board = fitView(window.getSize(), W, H);
    window.setView(board);

    BoardArt art;
    const Film film;
    Animation sPlayer(art.ship.texture, 92);
    Animation sBullet(art.bullet.texture, 24);

    SoundBuffer fireBuffer, bangLargeBuffer, bangSmallBuffer;
    fireBuffer.loadFromFile("music/fire.wav");
    bangLargeBuffer.loadFromFile("music/bangLarge.wav");
    bangSmallBuffer.loadFromFile("music/bangSmall.wav");
    Sound fire(fireBuffer), bangLarge(bangLargeBuffer), bangSmall(bangSmallBuffer);
    for (Sound *sound : {&fire, &bangLarge, &bangSmall})
        sound->setVolume(settings.sounds());

    Font font;
    font.loadFromFile(SOVIET_FONT);
    playIntro(window, font, sounds, film, settings.story());
    sounds.sputnik.pause();

    Dispatch dispatch(sounds);
    if (window.isOpen())
        dispatch.send("СВЯЗЬ УСТАНОВЛЕНА", "Contact established");

    int score = 0;
    int hull = FULL_HULL;
    int place = 0;
    bool scoreSaved = false;
    bool tolled = false; // dzwon na ekranie konca gry

    list<Entity *> entities;

    auto addAsteroid = [&](bool large, int x, int y)
    {
        // Kamien siega ok. 80-90% tekstury, stad 2.4 promienia
        int radius = large ? LARGE_RADIUS : SMALL_RADIUS;
        Animation rock(art.rocks[rand() % 3].texture, radius * 2.4f);
        asteroid *a = new asteroid();
        a->settings(rock, x, y, rand() % 360, radius);
        entities.push_back(a);
    };

    // Generowanie asteroid
    const float density = W / MIN_W * settings.asteroids();
    for (int i = 0; i < round(START_ASTEROIDS * density); i++)
        addAsteroid(true, rand() % int(W), rand() % H);

    // Generowanie statku
    player *p = new player();
    p->settings(sPlayer, 200, 200, 0, PLAYER_RADIUS);
    entities.push_back(p);

    Explosions explosions;
    ScreenShake shake;

    Clock sinceStart, sinceShot, sinceHit, sinceEnd;
    bool playing = true;

    while (window.isOpen() && playing)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();
            if (event.type == Event::KeyPressed && event.key.code == Keyboard::Escape)
                playing = false;
            // Puszczenie, nie wcisniecie: menu tez reaguje na puszczenie Entera
            if (hull == 0 && event.type == Event::KeyReleased && event.key.code == Keyboard::Return)
                playing = false;
        }

        bool focused = window.hasFocus() && hull > 0;
        if (focused && Mouse::isButtonPressed(Mouse::Left) && sinceShot.getElapsedTime() >= SHOT_DELAY)
        {
            bullet *b = new bullet();
            b->settings(sBullet, p->x, p->y, p->angle, 1);
            entities.push_back(b);
            fire.play();
            sinceShot.restart();
        }
        if (focused && Keyboard::isKeyPressed(Keyboard::D)) p->angle += 3;
        if (focused && Keyboard::isKeyPressed(Keyboard::A)) p->angle -= 3;
        p->thrust = focused && Keyboard::isKeyPressed(Keyboard::W);

        // Sprawdzanie kolizji
        for (auto a : entities)
            for (auto b : entities)
            {
                if (!a->life || !b->life || !isCollide(a, b))
                    continue;

                if (a->name == "asteroid" && b->name == "bullet")
                {
                    a->life = false;
                    b->life = false;
                    explosions.add(a->x, a->y, a->R / LARGE_RADIUS, ROCK_LIGHT, ROCK_DARK);

                    if (hull > 0) // pociski w locie po koncu gry juz nie licza sie do wyniku
                    {
                        score += 10;
                        if (score % PRAISE_EVERY == 0)
                        {
                            const char *praise[][2] = {
                                {"ОТЛИЧНАЯ РАБОТА, СОЮЗ!", "Excellent work, Soyuz!"},
                                {"ТАК ДЕРЖАТЬ!", "Keep it up!"},
                                {"МОСКВА ГОРДИТСЯ ВАМИ!", "Moscow is proud of you!"},
                            };
                            auto &words = praise[(score / PRAISE_EVERY - 1) % 3];
                            dispatch.send(words[0], words[1]);
                        }
                    }

                    if (a->R == LARGE_RADIUS)
                    {
                        bangLarge.play();
                        for (int i = 0; i < 2; i++)
                            addAsteroid(false, a->x, a->y);
                    }
                    else
                        bangSmall.play();
                }

                if (a->name == "player" && b->name == "asteroid" &&
                    hull > 0 && sinceHit.getElapsedTime() >= SHIELD_TIME)
                {
                    b->life = false;
                    bangLarge.play();

                    hull = max(0, hull - (b->R == LARGE_RADIUS ? LARGE_DAMAGE : SMALL_DAMAGE));
                    explosions.add(b->x, b->y, b->R / LARGE_RADIUS, ROCK_LIGHT, ROCK_DARK);
                    shake.hit(b->R == LARGE_RADIUS ? 12 : 6);
                    if (hull == 0)
                    {
                        explosions.add(p->x, p->y, 3, CREAM, RED);
                        shake.hit(ScreenShake::MAX_SHAKE);
                        dispatch.send("СВЯЗЬ ПОТЕРЯНА...", "Contact lost...", true);
                        sounds.alarm.stop();
                    }
                    else if (hull <= LARGE_DAMAGE)
                    {
                        dispatch.send("КРИТИЧЕСКОЕ ПОВРЕЖДЕНИЕ!", "Critical damage!", true);
                        sounds.alarm.play();
                    }
                    else
                        dispatch.send("КОРПУС ПОВРЕЖДЁН!", "Hull damaged!", true);
                    sinceHit.restart();
                }
            }

        // Dopiero po petli, zeby policzyc tez trafienia z tej samej klatki
        if (hull == 0 && !scoreSaved)
        {
            place = saveScore(score);
            scoreSaved = true;
            sinceEnd.restart();
        }
        if (hull == 0 && !tolled && sinceEnd.getElapsedTime().asSeconds() >= GAME_OVER_CUT)
        {
            bangLarge.play();
            sounds.bell.play();
            tolled = true;
        }

        if (rand() % int(SPAWN_EVERY / density) == 0)
            addAsteroid(true, 0, rand() % H);

        for (auto i = entities.begin(); i != entities.end();)
        {
            Entity *e = *i;
            e->update();

            if (!e->life)
            {
                i = entities.erase(i);
                delete e;
            }
            else
                i++;
        }

        explosions.update();
        shake.update();
        const View shaken = settings.shake() ? shake.apply(board) : board;

        window.clear(DARK_RED); // pasy po bokach planszy
        window.setView(shaken);
        drawCosmos(window, art, ScreenShake::MAX_SHAKE, sinceStart.getElapsedTime().asSeconds());
        window.setView(board);
        drawHud(window, font, score, hull, hull <= LARGE_DAMAGE); // pod obiektami, zeby ich nie zaslanial
        dispatch.draw(window, font, art.crew, art.pilots);
        window.setView(shaken);
        // Statek miga, dopoki jest nietykalny
        int shieldMs = sinceHit.getElapsedTime().asMilliseconds();
        bool shipVisible = hull > 0 &&
            (shieldMs >= SHIELD_TIME.asMilliseconds() || shieldMs / 150 % 2 == 0);
        if (shipVisible && p->thrust)
            drawFlame(window, p->x, p->y, p->angle);
        for (auto e : entities)
            if (e != p || shipVisible)
                e->draw(window);
        explosions.draw(window);
        window.setView(board);
        if (hull == 0)
            drawGameOver(window, font, art, score, place, sinceEnd.getElapsedTime().asSeconds());
        film.drawPrint(window);
        window.display();
    }

    sounds.alarm.stop();
    sounds.launch.stop();
    sounds.bell.stop();
    sounds.sputnik.play();

    // Wyjscie w trakcie gry tez zapisuje wynik
    if (!scoreSaved)
        saveScore(score);

    for (auto e : entities)
        delete e;
}

// Wspolna petla rekordow i opcji; drawContent dostaje szerokosc kartki
void showScreen(RenderWindow &window, const string &title, const string &subtitle,
                const function<void(const Font &, float)> &drawContent,
                const function<void(Keyboard::Key)> &pressKey = nullptr)
{
    Font font;
    font.loadFromFile(SOVIET_FONT);

    const MenuArt art;
    const Film film;
    Clock clock;
    bool showing = true;
    while (window.isOpen() && showing)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();
            if (event.type != Event::KeyPressed)
                continue;
            if (event.key.code == Keyboard::Escape)
                showing = false;
            else if (pressKey)
                pressKey(event.key.code);
        }
        drawScreen(window, font, art, title, subtitle, clock.getElapsedTime().asSeconds());
        drawContent(font, sheetWidth(window));
        film.drawPrint(window);
        window.display();
    }
}

void showLeaderboard(RenderWindow &window)
{
    const vector<ScoreEntry> scores = loadScores();
    showScreen(window, "РЕКОРДЫ", "LEADERBOARD",
               [&](const Font &font, float width) { drawLeaderboard(window, font, scores, width); });
}

// Zmiany slychac od razu, zapis przy wyjsciu z ekranu
void showSettings(RenderWindow &window, Settings &settings, Sounds &sounds, Music &music)
{
    int selected = 0;
    auto pressKey = [&](Keyboard::Key key)
    {
        int row = selected + (key == Keyboard::Down) - (key == Keyboard::Up);
        int direction = (key == Keyboard::Right) - (key == Keyboard::Left);
        if (row != selected && row >= 0 && row < SETTINGS_COUNT)
        {
            selected = row;
            sounds.key.play();
        }
        else if (direction != 0 && settings.change(selected, direction))
        {
            music.setVolume(settings.music());
            sounds.setVolume(settings.sounds());
            (Settings::isVolume(selected) ? sounds.count : sounds.key).play();
        }
    };
    showScreen(window, "НАСТРОЙКИ", "OPTIONS",
               [&](const Font &font, float width) { drawSettings(window, font, settings, selected, width); }, pressKey);
    settings.save();
}

int main()
{
    srand(time(0));

    // Jedyne okno: menu, ekrany i gra rysuja w nim na zmiane
    RenderWindow window(VideoMode::getDesktopMode(), utf8("Союз-53"), Style::Fullscreen, SMOOTH_EDGES);
    window.setFramerateLimit(60);
    window.setMouseCursorVisible(false);
    W = max(float(MIN_W), float(H) * window.getSize().x / window.getSize().y);
    const View screen = menuView(window.getSize());
    window.setView(screen);
    MainMenu menu(screen.getSize().x, screen.getSize().y);

    Image icon;
    if (icon.loadFromFile("images/logo.png"))
        window.setIcon(icon.getSize().x, icon.getSize().y, icon.getPixelsPtr());

    Settings settings;
    settings.load();

    Music music;
    music.setVolume(settings.music());
    if (music.openFromFile("music/music0.ogg"))
    {
        music.setLoop(true);
        music.play();
    }

    Sounds sounds;
    sounds.setVolume(settings.sounds());
    sounds.sputnik.play();

    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();

            if (event.type != Event::KeyReleased)
                continue;

            if (event.key.code == Keyboard::Up && menu.MoveUp()) sounds.key.play();
            if (event.key.code == Keyboard::Down && menu.MoveDown()) sounds.key.play();
            if (event.key.code == Keyboard::Return)
            {
                switch (menu.GetPressedItem())
                {
                case 0:
                    playGame(window, sounds, settings);
                    window.setView(screen);
                    break;
                case 1: showLeaderboard(window); break;
                case 2: showSettings(window, settings, sounds, music); break;
                case 3: window.close(); break;
                }
            }
        }

        menu.draw(window);
        window.display();
    }
    return 0;
}
