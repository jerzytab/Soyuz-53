#pragma once

// Ustawienia gracza: ekran opcji i zapis do pliku

#include "Soviet.h"
#include <algorithm>
#include <fstream>
#include <string>

using namespace std;
using namespace sf;

const char *const SETTINGS_FILE = "settings.txt";
const int VOLUME_STEP = 10;

const char *const DIFFICULTY_NAMES[3][2] = {
    {"ЛЁГКАЯ", "Easy"},
    {"ОБЫЧНАЯ", "Normal"},
    {"ТРУДНАЯ", "Hard"},
};
const float DIFFICULTY_ASTEROIDS[3] = {0.6f, 1, 1.4f}; // mnoznik liczby asteroid
const int BOSS_STRENGTH[3] = {125, 220, 290};              // tyle trafien wytrzymuje statek obcych
const int MOON_BOSS_STRENGTH[3] = {75, 110, 135};          // a tyle boss Ksiezyca
const int HEART_BOSS_STRENGTH[3] = {175, 320, 420};        // i finalowy boss

const char *const SETTING_NAMES[][2] = {
    {"МУЗЫКА", "Music"},
    {"ЗВУКИ", "Sound effects"},
    {"СЛОЖНОСТЬ", "Difficulty"},
    {"ИНТРО", "Stories before the missions"},
    {"ТРЯСКА", "Screen shake"},
};
const int SETTINGS_COUNT = 5;

struct Settings
{
    // Kolejnosc jak w SETTING_NAMES: glosnosci 0-100, trudnosc 0-2, przelaczniki 0-1
    int values[SETTINGS_COUNT] = {100, 100, 1, 1, 1};

    int music() const { return values[0]; }
    int sounds() const { return values[1]; }
    float asteroids() const { return DIFFICULTY_ASTEROIDS[values[2]]; }
    int bossStrength() const { return BOSS_STRENGTH[values[2]]; }
    int moonBossStrength() const { return MOON_BOSS_STRENGTH[values[2]]; }
    int heartBossStrength() const { return HEART_BOSS_STRENGTH[values[2]]; }
    bool story() const { return values[3]; }
    bool shake() const { return values[4]; }

    static bool isVolume(int row) { return row < 2; }
    static int highest(int row) { return isVolume(row) ? 100 : row == 2 ? 2 : 1; }

    // direction: -1 lub 1; false, gdy wartosc jest juz na koncu skali
    bool change(int row, int direction)
    {
        int next = values[row] + direction * (isVolume(row) ? VOLUME_STEP : 1);
        if (next < 0 || next > highest(row))
            return false;
        values[row] = next;
        return true;
    }

    void save() const
    {
        ofstream file(SETTINGS_FILE);
        for (int value : values)
            file << value << "\n";
    }

    void load()
    {
        ifstream file(SETTINGS_FILE);
        int value;
        for (int row = 0; row < SETTINGS_COUNT && file >> value; row++)
        {
            value = max(0, min(highest(row), value));
            values[row] = isVolume(row) ? value / VOLUME_STEP * VOLUME_STEP : value;
        }
    }
};

// Lista ustawien na kartce szerokosci width
inline void drawSettings(RenderTarget &target, const Font &font, const Settings &settings, int selected, float width)
{
    for (int row = 0; row < SETTINGS_COUNT; row++)
    {
        const float y = 158 + row * 102, middle = width - 150;
        const bool active = row == selected;
        if (active)
        {
            drawPolygon(target, {{-20, y - 11}, {width + 21, y - 15}, {width + 3, y + 77}, {-20, y + 79}}, INK);
            drawPolygon(target, {{-20, y - 6}, {width + 14, y - 10}, {width - 2, y + 72}, {-20, y + 74}}, GOLD);
            drawStar(target, 36, y + 32, 18, RED);
        }
        else if (row > 0 && row - 1 != selected)
            drawPolygon(target, {{40, y - 19}, {width - 40, y - 19}, {width - 40, y - 17}, {40, y - 17}}, SAND);

        const Color main = active ? DARK_RED : INK, small = active ? INK : DARK_RED;
        drawLabel(target, font, SETTING_NAMES[row][0], 28, 66, y + 2, main);
        drawLabel(target, font, SETTING_NAMES[row][1], 14, 67, y + 41, small);

        const int value = settings.values[row];
        if (Settings::isVolume(row))
        {
            for (int i = 0; i < 10; i++) // kreski jak na wskazniku kadluba
            {
                float x = middle - 88 + i * 18;
                drawPolygon(target, {{x, y + 8}, {x + 13, y + 8}, {x + 13, y + 34}, {x, y + 34}},
                            i < value / 10 ? main : Color(INK.r, INK.g, INK.b, 45));
            }
            drawLabel(target, font, to_string(value) + "%", 14, middle, y + 41, small, 0.5);
        }
        else
        {
            const char *const toggle[2][2] = {{"НЕТ", "Off"}, {"ДА", "On"}};
            auto name = row == 2 ? DIFFICULTY_NAMES[value] : toggle[value];
            drawLabel(target, font, name[0], 26, middle, y + 4, main, 0.5);
            drawLabel(target, font, name[1], 14, middle, y + 41, small, 0.5);
        }

        if (!active)
            continue;
        for (int side : {-1, 1}) // strzalki tylko tam, gdzie da sie jeszcze zmienic
        {
            Settings test = settings;
            if (test.change(row, side))
                drawPolygon(target, {{middle + side * 106, y + 8}, {middle + side * 124, y + 21}, {middle + side * 106, y + 34}}, RED);
        }
    }
}
