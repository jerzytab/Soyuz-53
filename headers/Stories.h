#pragma once

// Historie przed misjami. Pierwsza to intro z Intro.h, dwie nastepne prowadza na orbite i do wnetrza statku.
// Sceny rysuja jak w Intro.h: shot - numer ujecia, t - sekundy od jego poczatku

#include "Board.h"
#include "Intro.h"
#include <vector>

using namespace std;
using namespace sf;

// Rakieta z menu; angle: 0 - dziobem w gore, 90 - w prawo
inline void drawRocket(RenderTarget &target, const Poster &rocket, float x, float y, float scale, float angle, float t)
{
    Transform place;
    place.translate(x, y).rotate(angle).scale(scale, scale);
    const Vector2f nozzle = place.transformPoint(0, 268);
    drawGlow(target, nozzle.x, nozzle.y, 170 * scale, Color(180, 95, 30));
    const float flame = 130 + 60 * filmNoise(t * 2, 3);
    for (float part : {1.f, 0.62f})
        drawPolygon(target, {place.transformPoint(-19 * part, 258), place.transformPoint(19 * part, 258),
                             place.transformPoint(0, 262 + flame * part)}, part == 1 ? RED : GOLD);
    rocket.drawMiddle(target, x, y, scale, angle);
}

// Niebo z Ziemia na dole kadru; pas z podpisem zakrywa jej ciecie
inline void drawEarthBelow(RenderTarget &target, const BoardArt &art, float x, float top, float scale)
{
    const float sky = max((W + 60) / art.cosmos.width(), (H + 60) / art.cosmos.height());
    art.cosmos.draw(target, -30, -30, sky);
    drawGlow(target, x, top + 380 * scale, 520 * scale, Color(20, 45, 80));
    art.earth.draw(target, x - art.earth.width() * scale / 2, top, scale);
}

inline void drawShiningStar(RenderTarget &target, const BoardArt &art, float x, float y, float scale, float t)
{
    const float beat = 0.85f + 0.15f * sin(t * 8);
    drawGlow(target, x, y, 230 * scale * beat, Color(130, 80, 15));
    drawBlaze(target, x, y, 300 * scale * beat, Color(170, 120, 40), t * 14);
    art.star.drawMiddle(target, x, y, scale, t * 20);
}

// Wyrwa o poszarpanych brzegach, jak wydarta z papieru
inline void drawBreach(RenderTarget &target, float x, float y, float r, Color color)
{
    const float edge[] = {1, 0.62f, 0.9f, 0.7f, 1.1f, 0.66f, 0.84f, 0.6f, 1.05f, 0.72f, 0.88f, 0.58f, 0.98f, 0.7f};
    VertexArray hole(TriangleFan);
    hole.append(Vertex(Vector2f(x, y), color));
    for (int i = 0; i <= 14; i++)
    {
        const float angle = i * 360 / 14.f * DEGTORAD;
        hole.append(Vertex(Vector2f(x + cos(angle) * r * edge[i % 14], y + sin(angle) * r * 0.8f * edge[i % 14]), color));
    }
    target.draw(hole);
}

// ---- Misja 2: orbita ----

// Pokonany car lezy na Ksiezycu, a gwiazda ucieka w strone Ziemi
inline void drawTsarBeaten(RenderTarget &target, const StoryArt &art, int shot, float t, float)
{
    const BoardArt &board = art.board;
    if (shot == 1)
    {
        Camera camera(target, W / 2, H / 2, 1.02f, t, 2.5f);
        const float sky = max((W + 60) / board.cosmos.width(), (H + 60) / board.cosmos.height());
        board.cosmos.draw(target, -30, -30, sky);
        drawShiningStar(target, board, W / 2, 360 - 45 * t, 1.5f + 0.12f * t, t);
        return;
    }
    // Grunt zaczyna sie na 690, wiec kamera schodzi nizej, zeby bylo go widac nad podpisem
    Camera camera(target, W / 2, H / 2 + 150, 1.02f + 0.015f * t, t);
    drawMoon(target, board, 30, 40);
    drawSmoke(target, board.smoke, W * 0.3f, 640, t + 2);
    board.king.drawMiddle(target, W * 0.3f, 650, 0.62f, -84);
    drawFire(target, board.fire, W * 0.3f + 60, 705, 40, t);
    drawFire(target, board.fire, W * 0.3f - 120, 712, 26, t + 2);
    if (shot == 0)
    {
        drawShiningStar(target, board, W * 0.3f + 40, 420 - 14 * t, 0.7f, t);
        return;
    }
    const float way = easeOut(t / 2.4f), x = W * (0.32f + 0.4f * way), y = 330 + 90 * way;
    drawPolygon(target, {{W * 0.3f, 330}, {x, y - 12}, {x, y + 12}}, Color(GOLD.r, GOLD.g, GOLD.b, 120));
    drawShiningStar(target, board, x, y, 0.75f - 0.5f * way, t);
}

// Talerz zbliza sie do Ziemi, swieci na nia snopem i prowadzi cala flote
inline void drawInvasion(RenderTarget &target, const StoryArt &art, int shot, float t, float)
{
    const BoardArt &board = art.board;
    if (shot == 2)
    {
        Camera camera(target, W / 2, H / 2, 1 + 0.03f * t, t, 2);
        target.clear(INK);
        drawRays(target, W / 2, 300, 24, Color(92, 10, 14), t * 8);
        drawGlow(target, W / 2, 300, 420, Color(110, 22, 16));
        for (int i = 4; i >= 1; i--) // klucz: dalsze talerze sa mniejsze
            for (int side : {-1, 1})
            {
                const float scale = (1.15f - 0.17f * i) * (0.9f + 0.05f * t);
                board.minions[0].drawMiddle(target, W / 2 + side * (90 + i * W * 0.095f), 350 - i * 62 + sin(t * 3 + i) * 7, scale, side * 6);
            }
        const float mask = 0.95f + 0.05f * t;
        board.mask.drawMiddle(target, W / 2, 320, mask, sin(t * 1.5f) * 3);
        const float stare = 0.7f + 0.3f * sin(t * 7);
        for (int side : {-1, 1})
            drawGlow(target, W / 2 + (3 + side * 53) * mask, 320 + (-84 + side * 4) * mask, 42 * mask, Color(235 * stare, 45 * stare, 15 * stare));
        return;
    }
    Camera camera(target, W / 2, H / 2, shot == 0 ? 1.02f + 0.02f * t : 1.12f, t, shot == 1 && t < 0.4f ? 8 : 1.2f);
    const float earthX = W * 0.5f;
    drawEarthBelow(target, board, earthX, 290, 1.35f);
    if (shot == 0)
    {
        const float way = easeOut(t / 2.4f);
        drawSaucer(target, board.saucer, W * (0.95f - 0.33f * way), 90 + 70 * way, 0.06f + 0.42f * way, -12 + 8 * way, t);
        return;
    }
    const float x = W / 2 + sin(t * 1.4f) * 90, y = 150 + sin(t * 2.6f) * 7;
    drawBeam(target, art.beam, x, y + 40, 660, 190, t);
    drawSaucer(target, board.saucer, x, y, 0.55f, sin(t * 2.1f) * 4, t);
}

// Zaloga zawraca do domu i staje oko w oko z talerzem
inline void drawWayHome(RenderTarget &target, const StoryArt &art, int shot, float t, float)
{
    const BoardArt &board = art.board;
    Camera camera(target, W / 2, H / 2, 1.02f, t, shot == 2 && t < 0.4f ? 9 : 1.5f);
    if (shot == 0)
    {
        target.clear(RED);
        drawRays(target, W * 0.5f, 330, 24, DARK_RED, t * 10);
        drawStar(target, W * 0.36f, 300, 250 + t * 12, GOLD);
        const float scale = 0.74f + 0.012f * t, slide = 90 * (1 - easeOut(t / 0.5f));
        art.crew.draw(target, W + 4 - art.crew.width() * scale + slide, BAND + 40 - art.crew.height() * scale, scale);
    }
    if (shot == 1)
    {
        const float sky = 1.25f * max((W + 60) / board.cosmos.width(), (H + 60) / board.cosmos.height());
        board.cosmos.draw(target, -30 - t * 90, -60 + t * 20, sky);
        const float earth = 0.55f + 0.12f * t;
        board.earth.draw(target, W * 0.8f - board.earth.width() * earth / 2, 560 - 330 * earth, earth);
        for (int i = 0; i < 14; i++) // smugi pedu
        {
            const float y = 40 + i * 41, x = W * 1.2f - fmod(t * (1500 + i * 130 % 700) + i * 377, W * 1.6f);
            drawPolygon(target, {{x, y}, {x + 190, y + 36}, {x + 188, y + 39}, {x, y + 3}}, Color(CREAM.r, CREAM.g, CREAM.b, 90));
        }
        drawRocket(target, art.rocket, W * 0.36f + t * 22, 270 + t * 14 + sin(t * 6) * 4, 0.8f, 101, t);
    }
    if (shot == 2)
    {
        const float middle = W / 2, push = 160 * (1 - easeOut(t / 0.3f));
        target.clear(RED);
        drawRays(target, W * 0.22f, 330, 24, DARK_RED, t * 10);
        const Vector2f top(middle + 90, -20), bottom(middle - 90, BAND + 60);
        drawPolygon(target, {top, {W + 30, -20}, {W + 30, BAND + 60}, bottom}, NAVY);
        drawGlow(target, W * 0.77f, 300, 420, Color(30, 70, 80));
        drawPolygon(target, {{top.x - 9, top.y}, {top.x + 9, top.y}, {bottom.x + 9, bottom.y}, {bottom.x - 9, bottom.y}}, GOLD);
        drawRocket(target, art.rocket, W * 0.23f - push + t * 6, 310, 0.78f, 84, t);
        drawSaucer(target, board.saucer, W * 0.77f + push - t * 6, 300 + sin(t * 3) * 6, W < 1300 ? 0.62f : 0.72f, 5, t);
    }
}

// ---- Misja 3: wnetrze statku ----

// Talerz plonie nad Ziemia, ale w srodku cos bije
inline void drawSaucerHit(RenderTarget &target, const StoryArt &art, int shot, float t, float)
{
    const BoardArt &board = art.board;
    const float beat = pow(fabs(sin(t * 3.6f)), 6.f); // krotkie uderzenia jak serce
    if (shot == 0)
    {
        Camera camera(target, W / 2, H / 2, 1.04f, t, 5);
        drawEarthBelow(target, board, W * 0.35f, 330, 1.25f);
        const float x = W * 0.6f - t * 12, y = 200 + t * 26;
        drawSmoke(target, board.smoke, x + 60, y - 70, t + 3);
        drawSaucer(target, board.saucer, x, y, 0.7f, 16 + sin(t * 7) * 3, t);
        drawFire(target, board.fire, x - 130, y + 20, 52, t);
        drawFire(target, board.fire, x + 60, y + 78, 66, t + 2);
        return;
    }
    Camera camera(target, W / 2, H / 2, shot == 1 ? 1 + 0.02f * beat : 1.05f + 0.05f * t, t, 1.2f + 3 * beat);
    target.clear(INK);
    drawRays(target, W / 2, 300, 24, Color(60, 12, 16), t * 4);
    if (shot == 1)
    {
        drawSaucer(target, board.saucer, W / 2, 350, 1.25f, 8, t);
        drawGlow(target, W / 2 + 20, 240, 190 + 150 * beat, Color(70 + 150 * beat, 20 + 30 * beat, 15));
        drawFire(target, board.fire, W / 2 - 260, 415, 60, t);
        return;
    }
    // Przeswietlenie: sam cien talerza, a w kopule wiruje maszyna
    board.saucer.draw(target, W / 2 - board.saucer.width() * 0.85f, 330 - board.saucer.height() * 0.85f, 1.7f, Color(62, 44, 50));
    drawGlow(target, W / 2, 230, 260 + 120 * beat, Color(90 + 120 * beat, 30, 15));
    drawHeart(target, board.core, board.motor, W / 2, 230, t * 40, 142, 5, 0.75f + 0.05f * beat);
    drawGlow(target, W / 2, 230, 60, Color(230, 60, 30));
}

// Gwiazda z plakatu z 1953 roku okazuje sie maszyna
inline void drawSameStar(RenderTarget &target, const StoryArt &art, int shot, float t, float left)
{
    const BoardArt &board = art.board;
    if (shot == 0)
    {
        drawStarOverMoscow(target, art, 2, t + 0.5f, left);
        drawPolygon(target, {{-20, -20}, {W + 20, -20}, {W + 20, H}, {-20, H}}, Color(150, 95, 35, 80)); // stare zdjecie
        return;
    }
    Camera camera(target, W / 2, H / 2, 1 + 0.015f * t, t, shot == 1 ? 2 : 1.2f);
    const float y = 305, size = 1.2f;
    if (shot == 1)
    {
        target.clear(NAVY);
        const float sky = max((W + 60) / board.cosmos.width(), (H + 60) / board.cosmos.height());
        board.cosmos.draw(target, -30, -30, sky, Color(140, 140, 170));
        for (int i = 0; i < 5; i++) // silniki dolatuja jeden po drugim i skladaja sie w gwiazde
        {
            const float direction = -90 + i * 72 + t * 12, come = easeOut((t - 0.2f - i * 0.3f) / 0.45f);
            const float reach = (142 + 1100 * (1 - come)) * size;
            drawMotor(target, board.motor, W / 2 + cos(direction * DEGTORAD) * reach, y + sin(direction * DEGTORAD) * reach, direction, size);
        }
        drawShiningStar(target, board, W / 2, y, 1.1f, t);
        return;
    }
    target.clear(RED);
    drawRays(target, W / 2, y, 24, DARK_RED, -t * 12);
    drawGlow(target, W / 2, y, 420, Color(120, 60, 10));
    drawHeart(target, board.core, board.motor, W / 2, y, -61 + t * 55, 142, 5, 1.25f);
    drawGlow(target, W / 2, y, 60 + 14 * sin(t * 8), Color(230, 60, 30));
}

// Kosmonauta rusza, rakieta wpada w wyrwe i pedzi korytarzem ku sercu
inline void drawFlyInside(RenderTarget &target, const StoryArt &art, int shot, float t, float)
{
    const BoardArt &board = art.board;
    if (shot == 0)
    {
        Camera camera(target, W / 2, H / 2, 1 + 0.02f * t, t);
        target.clear(RED);
        drawRays(target, W / 2, 290, 24, DARK_RED, t * 10);
        drawStar(target, W / 2, 300, 300, CREAM);
        drawStar(target, W / 2, 300, 280, GOLD);
        const float scale = 0.68f, rise = 600 * (1 - easeOut(t / 0.45f));
        board.hero.draw(target, W / 2 - board.hero.width() * scale / 2, 24 + rise, scale);
        return;
    }
    if (shot == 1)
    {
        Camera camera(target, W / 2, H / 2, 1.02f + 0.05f * t, t, 2);
        drawEarthBelow(target, board, W * 0.25f, 400, 1.1f);
        const float x = W * 0.66f, y = 270, way = min(1.f, t / 2.1f);
        drawSaucer(target, board.saucer, x, y, 1.05f, 7, t);
        const Vector2f hole(x - 70, y - 85);
        drawBreach(target, hole.x, hole.y, 78, CREAM);
        drawBreach(target, hole.x, hole.y, 66, INK);
        drawGlow(target, hole.x, hole.y, 110, Color(190, 70, 20));
        if (way < 1)
            drawRocket(target, art.rocket, -120 + (hole.x + 120) * way, 480 + (hole.y - 480) * way, 0.62f * (1 - way) + 0.05f, 72, t);
        drawFire(target, board.fire, hole.x + 48, hole.y + 62, 34, t + 1);
        drawFire(target, board.fire, hole.x - 44, hole.y + 52, 24, t + 3);
        drawFire(target, board.fire, x + 150, y + 85, 58, t);
        return;
    }
    Camera camera(target, W / 2, H / 2 + 60, 1.02f, t, 4);
    drawShip(target, board, 90, t * 1100);
    const float near = easeOut(t / 2.4f), x = W * (1.02f - 0.25f * near);
    drawGlow(target, x, 370, 300 + 160 * near, Color(150, 45, 20));
    drawHeart(target, board.core, board.motor, x, 370, t * 70, 142, 5, 0.35f + 0.65f * near, Color(34, 16, 22));
    drawGlow(target, x, 370, 60 + 40 * near, Color(235, 70, 30));
    drawRocket(target, art.rocket, W * 0.27f + sin(t * 5) * 8, 390 + sin(t * 7) * 5, 0.72f, 88, t);
}

// Kolejnosc jak w MISSIONS
const vector<Plate> STORIES[] = {
    STORY,
    {
        {"ЛУНА", "ЦАРЬ РАЗБИТ,\nНО ЗВЕЗДА УШЛА.", "The Tsar is beaten, but the star got away.", drawTsarBeaten, {2.2f, 4.2f}, &Sounds::launch},
        {"ТРЕВОГА", "ТАРЕЛКА ПРИШЕЛЬЦЕВ\nЛЕТИТ К ЗЕМЛЕ!", "The alien saucer is flying to Earth!", drawInvasion, {2.4f, 4.6f}, &Sounds::saucer},
        {"ОРБИТА", "ЭКИПАЖ, ДОМОЙ!\nЗАЩИТИТЬ РОДИНУ!", "Crew, back home! Defend the Motherland!", drawWayHome, {2.2f, 4.4f}, &Sounds::launch},
    },
    {
        {"ПОБЕДА?", "ТАРЕЛКА ПОДБИТА.\nНО ВНУТРИ ЧТО-ТО БЬЁТСЯ.", "The saucer is hit. But something is beating inside it.", drawSaucerHit, {2.2f, 4.4f}, &Sounds::bell},
        {"1953", "ЭТО ТА САМАЯ\nВИФЛЕЕМСКАЯ ЗВЕЗДА!", "It is the very same Star of Bethlehem!", drawSameStar, {1.8f, 4.6f}, &Sounds::saucer},
        {"ВНУТРЬ!", "ПОГАСИТЬ ЗВЕЗДУ\nРАЗ И НАВСЕГДА!", "Put out the star once and for all!", drawFlyInside, {2.0f, 4.4f}, &Sounds::launch},
    },
};
