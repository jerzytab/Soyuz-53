#pragma once

#include "SFML/Graphics.hpp"
#include "Soviet.h"
#include <algorithm>
#include <fstream>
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
};

// Kazda linia pliku to "wynik data", od najlepszego
inline vector<ScoreEntry> loadScores()
{
    vector<ScoreEntry> scores;
    ifstream file(LEADERBOARD_FILE);
    ScoreEntry entry;
    while (file >> entry.score >> entry.date)
        scores.push_back(entry);
    return scores;
}

// Zwraca miejsce w tablicy (od 1) albo 0, gdy wynik sie nie zmiescil
inline int saveScore(int score)
{
    if (score <= 0)
        return 0;

    char date[11];
    time_t now = time(0);
    strftime(date, sizeof(date), "%Y-%m-%d", localtime(&now));

    vector<ScoreEntry> scores = loadScores();
    auto spot = find_if(scores.begin(), scores.end(),
                        [&](const ScoreEntry &e) { return e.score < score; });
    size_t place = spot - scores.begin() + 1;
    if (place > LEADERBOARD_SIZE)
        return 0;

    scores.insert(spot, ScoreEntry{score, date});
    if (scores.size() > LEADERBOARD_SIZE)
        scores.resize(LEADERBOARD_SIZE);

    ofstream file(LEADERBOARD_FILE);
    for (auto &e : scores)
        file << e.score << " " << e.date << "\n";
    return place;
}

inline void drawLeaderboard(RenderTarget &target, const Font &font, const vector<ScoreEntry> &scores)
{
    drawPaper(target, font, "РЕКОРДЫ", "LEADERBOARD");
    const float k = target.getView().getSize().x / 960; // kolumny szersze na szerszym ekranie
    if (scores.empty())
        drawLabel(target, font, "ПОКА НЕТ РЕКОРДОВ", 30, 50, 330, DARK_RED);

    for (size_t i = 0; i < scores.size() && i < LEADERBOARD_SIZE; i++)
    {
        float y = 150 + i * 50;
        Color color = i == 0 ? CREAM : INK;
        if (i == 0)
            drawPolygon(target, {{0, y - 4}, {560 * k, y - 4}, {560 * k - 12, y + 42}, {0, y + 42}}, RED);
        drawLabel(target, font, to_string(i + 1) + ".", 28, 90, y, color, 1);
        drawLabel(target, font, to_string(scores[i].score), 28, 240 * k, y, color, 1);
        drawLabel(target, font, scores[i].date, 28, 520 * k, y, color, 1);
    }
}
