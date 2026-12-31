#pragma once

// Wybor misji: obrazki na kartce papieru, a nieodblokowane misje pod pieczatka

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

// Zablokowana misja: obrazek ginie w mroku, a na nim ukosna pieczatka
inline void drawLock(RenderTarget &target, const Font &font, float x, float y, float w, float h)
{
    drawPolygon(target, {{x, y}, {x + w, y}, {x + w, y + h}, {x, y + h}}, Color(INK.r, INK.g, INK.b, 215));
    const float middle = x + w / 2, top = y + h / 2 - 22, half = 104;
    for (float grow : {5.f, 0.f})
        drawPolygon(target, {{middle - half - grow, top + 6 - grow}, {middle + half + 6 + grow, top - 6 - grow},
                             {middle + half - 4 + grow, top + 40 + grow}, {middle - half - 8 - grow, top + 50 + grow}}, grow > 0 ? CREAM : RED);
    drawLabel(target, font, "ЗАКРЫТО", 28, middle, top + 3, CREAM, 0.5);
}

// Wszystkie misje; dalsze niz unlocked sa zablokowane. width: szerokosc kartki
inline void drawMissions(RenderTarget &target, const Font &font, const MissionArt &art, int unlocked, int selected, float width, float t)
{
    for (int i = 0; i < MISSION_COUNT; i++)
    {
        const Mission &mission = MISSIONS[i];
        const float y = 158 + i * 176, h = 122, w = min(400.f, width * 0.45f), x = width - 48 - w;
        const bool active = i == selected, locked = i >= unlocked;
        if (active)
        {
            drawPolygon(target, {{-20, y - 25}, {width + 21, y - 29}, {width - 2, y + h + 25}, {-20, y + h + 27}}, INK);
            drawPolygon(target, {{-20, y - 20}, {width + 14, y - 24}, {width - 8, y + h + 20}, {-20, y + h + 22}}, GOLD);
            drawStar(target, 40, y + 56, 22, RED);
        }
        const Color faded(150, 135, 115);
        const Color main = locked ? faded : active ? DARK_RED : INK, small = locked ? faded : active ? INK : DARK_RED;
        drawLabel(target, font, "МИССИЯ " + to_string(i + 1), 22, 76, y - 8, small);
        drawLabel(target, font, mission.place, width > 700 ? 46 : 30, 74, y + (width > 700 ? 20 : 28), main);
        drawLabel(target, font, locked ? "Finish mission " + to_string(i) + " first" : mission.englishPlace, locked ? 15 : 18, 77, y + 82, small);
        drawMissionPicture(target, art, mission.where, x, y, w, h, t);
        if (locked)
            drawLock(target, font, x, y, w, h);
    }
}
