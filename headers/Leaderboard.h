#pragma once

#include "SFML/Graphics.hpp"
#include "Commander.h"
#include "Soviet.h"
#include <algorithm>
#include <fstream>
#include <sstream>
#include <string>
#include <time.h>
#include <vector>

using namespace std;
using namespace sf;

const char *const LEADERBOARD_FILE = "leaderboard_score.txt";
const size_t LEADERBOARD_SIZE = 10;

struct ScoreEntry
{
    int score;
    string date;
    int commander = 0; // numer od 1; 0 w starych wpisach, sprzed wyboru dowodcy
};

// Kazda linia pliku to "wynik data dowodca", od najlepszego
inline vector<ScoreEntry> loadScores()
{
    vector<ScoreEntry> scores;
    ifstream file(LEADERBOARD_FILE);
    string line;
    while (getline(file, line))
    {
        ScoreEntry entry;
        istringstream words(line);
        if (!(words >> entry.score >> entry.date))
            continue;
        if (!(words >> entry.commander) || entry.commander < 0 || entry.commander > COMMANDER_COUNT)
            entry.commander = 0;
        scores.push_back(entry);
    }
    return scores;
}

// Zwraca miejsce w tablicy (od 1) albo 0, gdy wynik sie nie zmiescil.
// earlier: najlepszy zapisany wynik tej samej gry; nowy zastepuje go tylko wtedy, gdy jest wyzszy
inline int saveScore(int score, int earlier = 0, int commander = 0)
{
    if (score <= earlier)
        return 0;

    char date[11];
    time_t now = time(0);
    strftime(date, sizeof(date), "%Y-%m-%d", localtime(&now));

    vector<ScoreEntry> scores = loadScores();
    auto old = find_if(scores.begin(), scores.end(),
                       [&](const ScoreEntry &e) { return e.score == earlier; });
    if (earlier > 0 && old != scores.end())
        scores.erase(old);
    auto spot = find_if(scores.begin(), scores.end(),
                        [&](const ScoreEntry &e) { return e.score < score; });
    size_t place = spot - scores.begin() + 1;
    if (place > LEADERBOARD_SIZE)
        return 0;

    scores.insert(spot, ScoreEntry{score, date, commander});
    if (scores.size() > LEADERBOARD_SIZE)
        scores.resize(LEADERBOARD_SIZE);

    ofstream file(LEADERBOARD_FILE);
    for (auto &e : scores)
        file << e.score << " " << e.date << " " << e.commander << "\n";
    return place;
}

// Wiersze tabeli na kartce szerokosci width
inline void drawLeaderboard(RenderTarget &target, const Font &font, const CommanderArt &art, const vector<ScoreEntry> &scores, float width)
{
    if (scores.empty())
        drawLabel(target, font, "ПОКА НЕТ РЕКОРДОВ", 30, 50, 330, DARK_RED);

    for (size_t i = 0; i < scores.size() && i < LEADERBOARD_SIZE; i++)
    {
        float y = 150 + i * 52;
        Color color = i == 0 ? CREAM : INK;
        if (i == 0)
        {
            drawPolygon(target, {{-20, y - 6}, {width + 19, y - 9}, {width + 3, y + 46}, {-20, y + 48}}, INK);
            drawPolygon(target, {{-20, y - 2}, {width + 12, y - 5}, {width - 2, y + 42}, {-20, y + 44}}, RED);
            drawStar(target, 34, y + 20, 14, GOLD);
        }
        else if (i > 1)
            drawPolygon(target, {{40, y - 8}, {width - 40, y - 8}, {width - 40, y - 6}, {40, y - 6}}, SAND);
        drawLabel(target, font, to_string(i + 1) + ".", 28, 95, y, color, 1);
        drawLabel(target, font, to_string(scores[i].score), 28, width * 0.36f, y, color, 1);
        if (scores[i].commander > 0)
        {
            art.drawFace(target, scores[i].commander - 1, width * 0.36f + 24, y + 1, 34);
            if (width > 700)
                drawLabel(target, font, COMMANDERS[scores[i].commander - 1].name, 22, width * 0.36f + 74, y + 4, color);
        }
        drawLabel(target, font, scores[i].date, 28, width - 50, y, color, 1);
    }
}
