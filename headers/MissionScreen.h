#pragma once

// Wybor misji: odblokowane misje jako obrazki na kartce papieru

#include "Game.h"
#include <string>

using namespace std;
using namespace sf;

struct MissionArt
{
    Poster cosmos{"game/cosmos.jpg"}, earth{"game/earth.png"}, saucer{"game/saucer.png"};
    Poster moon{"game/moon.png"}, king{"game/king.png"};
    Poster wall{"game/wall.png"}, core{"game/core.png"}, motor{"game/motor.png"};
};

// Wycinek obrazka od lewego gornego rogu cut
inline void drawPart(RenderTarget &target, const Poster &poster, IntRect cut, float x, float y, float scale)
{
    Sprite part(poster.texture, cut);
    part.setPosition(x, y);
    part.setScale(scale, scale);
    target.draw(part);
}

// Obrazek misji w papierowej ramce: miejsce i boss
inline void drawMissionPicture(RenderTarget &target, const MissionArt &art, Place where, float x, float y, float w, float h, float t)
{
    drawPolygon(target, {{x - 9, y - 9}, {x + w + 9, y - 9}, {x + w + 9, y + h + 9}, {x - 9, y + h + 9}}, INK);
    drawPolygon(target, {{x - 5, y - 5}, {x + w + 5, y - 5}, {x + w + 5, y + h + 5}, {x - 5, y + h + 5}}, CREAM);
    drawPart(target, art.cosmos, IntRect(300, 80, w / 0.5f, h / 0.5f), x, y, 0.5f);
    const float middle = x + w / 2, k = h / 196; // proporcje dobrane dla obrazka wysokosci 196
    if (where == MOON)
    {
        const float king = 0.28f * k;
        drawPart(target, art.moon, IntRect(500, 0, w / 0.5f, 150 * k), x, y + h - 75 * k, 0.5f);
        art.king.draw(target, middle - art.king.width() * king / 2, y + h - 14 * k - art.king.height() * king, king);
    }
    else if (where == SHIP)
    {
        const float wall = 0.42f;
        drawPart(target, art.wall, IntRect(800 - w / wall / 2, 330 - h / wall / 2, w / wall, h / wall), x, y, wall);
        drawHeart(target, art.core, art.motor, middle, y + h / 2, t * 20, 142, 5, 0.42f * k);
    }
    else
    {
        const float earth = 0.34f * k, shown = 78 * k;
        drawPart(target, art.earth, IntRect(0, 0, art.earth.width(), shown / earth), middle - art.earth.width() * earth / 2, y + h - shown, earth);
        art.saucer.drawMiddle(target, middle, y + 70 * k + sin(t * 1.4f) * 4 * k, 0.3f * k, sin(t) * 3);
    }
}

// count: ile misji pokazac; width: szerokosc kartki
inline void drawMissions(RenderTarget &target, const Font &font, const MissionArt &art, int count, int selected, float width, float t)
{
    const bool tight = count > 2; // trzy misje mieszcza sie tylko w nizszych wierszach
    for (int i = 0; i < count; i++)
    {
        const Mission &mission = MISSIONS[i];
        const float y = 158 + i * (tight ? 176 : 258), h = tight ? 122 : 196, w = min(400.f, width * 0.45f), x = width - 48 - w;
        const bool active = i == selected;
        if (active)
        {
            drawPolygon(target, {{-20, y - 25}, {width + 21, y - 29}, {width - 2, y + h + 25}, {-20, y + h + 27}}, INK);
            drawPolygon(target, {{-20, y - 20}, {width + 14, y - 24}, {width - 8, y + h + 20}, {-20, y + h + 22}}, GOLD);
            drawStar(target, 40, y + (tight ? 56 : 86), 22, RED);
        }
        const Color main = active ? DARK_RED : INK, small = active ? INK : DARK_RED;
        drawLabel(target, font, "МИССИЯ " + to_string(i + 1), 22, 76, y + (tight ? -8 : 22), small);
        drawLabel(target, font, mission.place, width > 700 ? 46 : 30, 74, y + (tight ? 20 : 50) + (width > 700 ? 0 : 8), main);
        drawLabel(target, font, mission.englishPlace, 18, 77, y + (tight ? 82 : 112), small);
        drawMissionPicture(target, art, mission.where, x, y, w, h, t);
    }
}
