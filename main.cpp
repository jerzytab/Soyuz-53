#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <functional>
#include <stdlib.h>
#include <string>
#include <time.h>

#include "headers/Main.h"
#include "headers/Soviet.h"
#include "headers/MainMenu.h"
#include "headers/Sounds.h"
#include "headers/Settings.h"
#include "headers/Leaderboard.h"
#include "headers/Game.h"

using namespace std;
using namespace sf;

// Menu i ekrany maja wysokosc 720 i szerokosc dopasowana do monitora, co najmniej 960
View menuView(Vector2u size)
{
    return fitView(size, max(960.f, 720.f * size.x / size.y), 720);
}

// Wspolna petla rekordow i opcji; drawContent dostaje szerokosc kartki
void showScreen(RenderWindow &window, Sounds &sounds, const string &title, const string &subtitle,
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
        sounds.music.update();
        sounds.music.draw(window);
        film.drawPrint(window);
        window.display();
    }
}

void showLeaderboard(RenderWindow &window, Sounds &sounds)
{
    const vector<ScoreEntry> scores = loadScores();
    showScreen(window, sounds, "РЕКОРДЫ", "LEADERBOARD",
               [&](const Font &font, float width) { drawLeaderboard(window, font, scores, width); });
}

// Zmiany slychac od razu, zapis przy wyjsciu z ekranu
void showSettings(RenderWindow &window, Settings &settings, Sounds &sounds)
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
            sounds.music.setVolume(settings.music());
            sounds.setVolume(settings.sounds());
            (Settings::isVolume(selected) ? sounds.count : sounds.key).play();
        }
    };
    showScreen(window, sounds, "НАСТРОЙКИ", "OPTIONS",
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

    Sounds sounds;
    sounds.setVolume(settings.sounds());
    sounds.music.setVolume(settings.music());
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
                    Game(window, sounds, settings).run();
                    window.setView(screen);
                    break;
                case 1: showLeaderboard(window, sounds); break;
                case 2: showSettings(window, settings, sounds); break;
                case 3: window.close(); break;
                }
            }
        }

        menu.draw(window);
        window.setView(screen);
        sounds.music.update();
        sounds.music.draw(window);
        window.display();
    }
    return 0;
}
