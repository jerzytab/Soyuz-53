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
#include "headers/MissionScreen.h"
#include "headers/CommanderScreen.h"
#include "headers/Progress.h"

using namespace std;
using namespace sf;

// Menu i ekrany maja wysokosc 720 i szerokosc dopasowana do monitora, co najmniej 960
View menuView(Vector2u size)
{
    return fitView(size, max(960.f, 720.f * size.x / size.y), 720);
}

// Wspolna petla rekordow, opcji i wyboru; drawContent dostaje szerokosc kartki, a bez tytulu rysuje caly ekran.
// Zwraca true, gdy gracz zatwierdzil wybor Enterem (tylko z choice)
bool showScreen(RenderWindow &window, Sounds &sounds, const string &title, const string &subtitle,
                const function<void(const Font &, float)> &drawContent,
                const function<void(Keyboard::Key)> &pressKey = nullptr, bool choice = false)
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
            if (choice && event.type == Event::KeyReleased && event.key.code == Keyboard::Return)
                return true;
            if (event.type != Event::KeyPressed)
                continue;
            if (event.key.code == Keyboard::Escape)
                showing = false;
            else if (pressKey)
                pressKey(event.key.code);
        }
        if (!title.empty())
            drawScreen(window, font, art, title, subtitle, clock.getElapsedTime().asSeconds());
        drawContent(font, sheetWidth(window));
        sounds.music.update();
        sounds.music.draw(window);
        film.drawPrint(window);
        window.display();
    }
    return false;
}

void showLeaderboard(RenderWindow &window, Sounds &sounds)
{
    const vector<ScoreEntry> scores = loadScores();
    const CommanderArt art;
    showScreen(window, sounds, "РЕКОРДЫ", "LEADERBOARD",
               [&](const Font &font, float width) { drawLeaderboard(window, font, art, scores, width); });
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

// Numer misji albo -1, gdy gracz wrocil do menu. Na poczatku wskazana jest najdalsza odblokowana
int chooseMission(RenderWindow &window, Sounds &sounds)
{
    const int unlocked = loadUnlocked(MISSION_COUNT);
    const MissionArt art;
    Clock clock;
    int selected = unlocked - 1;
    auto pressKey = [&](Keyboard::Key key)
    {
        int row = selected + (key == Keyboard::Down) - (key == Keyboard::Up);
        if (row == selected || row < 0 || row >= unlocked)
            return;
        selected = row;
        sounds.key.play();
    };
    bool chosen = showScreen(window, sounds, "МИССИИ", "CHOOSE A MISSION", [&](const Font &font, float width)
    {
        drawMissions(window, font, art, unlocked, selected, width, clock.getElapsedTime().asSeconds());
    }, pressKey, true);
    return chosen ? selected : -1;
}

// Zmienia commander; false, gdy gracz sie cofnal
bool chooseCommander(RenderWindow &window, Sounds &sounds, int &commander)
{
    const CommanderArt art;
    Clock clock;
    auto pressKey = [&](Keyboard::Key key)
    {
        const int step = (key == Keyboard::Right) - (key == Keyboard::Left);
        if (step == 0)
            return;
        commander = (commander + step + COMMANDER_COUNT) % COMMANDER_COUNT;
        sounds.key.play();
    };
    return showScreen(window, sounds, "", "", [&](const Font &font, float)
    {
        drawCommanders(window, font, art, commander, clock.getElapsedTime().asSeconds());
    }, pressKey, true);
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
    int commander = 0; // ostatnio wybrany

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
                {
                    // Esc przy dowodcy wraca do misji
                    int mission = chooseMission(window, sounds);
                    while (mission >= 0 && !chooseCommander(window, sounds, commander) && window.isOpen())
                        mission = chooseMission(window, sounds);
                    if (mission >= 0 && window.isOpen())
                        Game(window, sounds, settings, commander).run(mission);
                    window.setView(screen);
                    break;
                }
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
