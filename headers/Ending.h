#pragma once

// Zakonczenie po ostatnim bossie: ludzkosc wygrywa wojne. Kolaz z plakatow z lat 1941-1945,
// sceny rysuja jak w Intro.h i Stories.h. Po nim wchodzi plakat z wynikiem z Victory.h

#include "Stories.h"
#include "Victory.h"
#include <vector>

using namespace std;
using namespace sf;

struct EndingArt
{
    Poster soldier{"ending/soldier.png"}, sky{"ending/sky.jpg"}, ground{"ending/ground.png"};              // Awwakumow
    Poster workers{"ending/workers.png"}, tank{"ending/tank.png"}, plane{"ending/plane.png"}, factory{"ending/factory.jpg"}; // Lisicki
};

// Wczytane przy pierwszej scenie: zakonczenie widzi tylko ten, kto wygral
inline const EndingArt &endingArt()
{
    static const EndingArt art;
    return art;
}

// Zolnierz ze sztandarem; x, y to stopy. Siatka faluje tylko tam, gdzie material jest luzny
inline void drawSoldier(RenderTarget &target, const Poster &soldier, float x, float y, float scale, float t)
{
    const int cells = 40;
    const float w = soldier.width(), h = soldier.height();
    auto limit = [](float value) { return max(0.f, min(1.f, value)); };
    auto corner = [&](int column, int row)
    {
        const float px = w * column / cells, py = h * row / cells;
        const float flag = max(limit((px - 150) / 700) * limit((300 - py) / 110), limit((px - 770) / 130) * limit((470 - py) / 90));
        const float cape = limit((px - 1030) / 90) * limit((py - 560) / 60) * limit((900 - py) / 100) * 0.5f;
        const float loose = max(flag, cape), wave = px * 0.013f + py * 0.004f - t * 6.5f;
        const Vector2f moved(px + cos(wave) * 8 * loose, py + sin(wave) * 20 * loose);
        return Vertex(Vector2f(x + (moved.x - w * 0.62f) * scale, y + (moved.y - h) * scale), Vector2f(px, py));
    };
    VertexArray mesh(Quads);
    for (int row = 0; row < cells; row++)
        for (int column = 0; column < cells; column++)
            for (Vector2i step : {Vector2i(0, 0), Vector2i(1, 0), Vector2i(1, 1), Vector2i(0, 1)})
                mesh.append(corner(column + step.x, row + step.y));
    target.draw(mesh, &soldier.texture);
}

inline void drawWarSky(RenderTarget &target, const EndingArt &art, Color color = Color::White)
{
    const float scale = max((W + 80) / art.sky.width(), 700 / art.sky.height());
    art.sky.draw(target, (W - art.sky.width() * scale) / 2, -40, scale, color);
}

// Zryta ziemia z drutem kolczastym
inline void drawBattlefield(RenderTarget &target, const EndingArt &art, float top)
{
    const float scale = (W + 80) / art.ground.width();
    art.ground.draw(target, -40, top - 118 * scale, scale);
}

// Czolg jedzie w prawo; y to spod prawej gasienicy
inline void drawTank(RenderTarget &target, const EndingArt &art, float x, float y, float scale, float t)
{
    const float jolt = fabs(sin(t * 11)) * 5 * scale, rock = sin(t * 5.5f) * 1.2f;
    art.tank.drawMiddle(target, x, y - 170 * scale - jolt, scale, rock);
}

// Snopy reflektorow kolysza sie po niebie
inline void drawSearchlights(RenderTarget &target, float t)
{
    for (int i = 0; i < 4; i++)
    {
        const float x = W * (0.12f + 0.25f * i), a = (-90 + sin(t * 0.9f + i * 1.7f) * 24) * DEGTORAD;
        const Vector2f base(x, BAND + 40), dir(cos(a), sin(a)), side(-dir.y, dir.x);
        VertexArray light(Triangles);
        light.append(Vertex(base, Color(150, 150, 110)));
        light.append(Vertex(base + dir * 900.f + side * 75.f, Color::Black));
        light.append(Vertex(base + dir * 900.f - side * 75.f, Color::Black));
        target.draw(light, BlendAdd);
    }
}

inline void drawSalute(RenderTarget &target, float t, float lowest)
{
    const Color colors[] = {GOLD, CREAM, Color(244, 90, 60), Color(150, 210, 230)};
    for (int i = 0; i < 9; i++)
    {
        const float clock = t + 0.5f - i * 0.21f, cycle = 1.9f;
        if (clock < 0)
            continue;
        const int round = clock / cycle;
        const float x = fmod(0.13f + i * 0.31f + round * 0.17f, 1.f) * W, y = 60 + (i * 97 + round * 61) % int(lowest - 60);
        const float age = fmod(clock, cycle) / cycle;
        drawGlow(target, x, y, 230 * (1 - age), Color(90 * (1 - age), 60 * (1 - age), 25 * (1 - age)));
        drawFirework(target, x, y, 120 + i % 3 * 45, age, colors[i % 4]);
    }
}

// Fabryka, kolumna czolgow i bitwa z flota pod niebem jak z plakatu
inline void drawFront(RenderTarget &target, const StoryArt &story, int shot, float t, float)
{
    const EndingArt &art = endingArt();
    if (shot == 0)
    {
        const float beat = pow(fabs(sin(t * 4.2f)), 10.f); // uderzenia mlota
        Camera camera(target, W / 2, H / 2, 1.02f + 0.012f * t, t, 1.2f + 4 * beat);
        const float scale = max((W + 200) / art.factory.width(), 660 / art.factory.height());
        art.factory.draw(target, -30 - t * 22, -30, scale);
        drawGlow(target, W * 0.72f, 380, 360 + 120 * beat, Color(120 + 90 * beat, 55 + 30 * beat, 12));
        drawTank(target, art, W * 0.78f + t * 26, 615, 0.62f, t);
        art.workers.draw(target, -30 * (1 - easeOut(t / 0.5f)) - 6, 14, 1);
        return;
    }
    if (shot == 1)
    {
        Camera camera(target, W / 2, H / 2, 1.02f, t, 4);
        target.clear(RED);
        drawRays(target, W * 0.3f, 640, 26, DARK_RED, t * 8);
        for (int i = 0; i < 3; i++)
            art.plane.draw(target, -420 + t * 330 - i * 330 + W * 0.35f, 24 + i * 58 + sin(t * 3 + i) * 5, 0.5f - i * 0.07f);
        drawTank(target, art, W * 0.16f + t * 70, 520, 0.5f, t + 2);
        drawTank(target, art, W * 0.90f + t * 70, 540, 0.55f, t + 4);
        drawTank(target, art, W * 0.36f + t * 120, 625, 0.95f, t);
        return;
    }
    Camera camera(target, W / 2, H / 2, 1.03f, t, 5);
    drawWarSky(target, art, Color(235, 150, 120));
    const BoardArt &board = story.board;
    for (int i = 0; i < 5; i++) // talerze wybuchaja jeden po drugim
    {
        const float x = W * (0.55f + 0.1f * i) - t * 40, y = 90 + (i * 131) % 330, since = t - 0.35f - i * 0.4f;
        if (since < 0)
            board.minions[0].drawMiddle(target, x, y + sin(t * 4 + i) * 8, 0.95f, sin(t * 3 + i) * 6);
        else
        {
            drawGlow(target, x, y, 190 * max(0.f, 1 - since), Color(230, 120, 30));
            if (since < 1)
                drawFirework(target, x, y, 170, since, i % 2 ? RED : GOLD);
        }
    }
    for (int i = 0; i < 3; i++)
    {
        const float x = -560 + easeOut(t / 2.6f) * W * 0.62f - i * 120, y = 60 + i * 165 + sin(t * 3 + i) * 6, size = 0.62f - i * 0.05f;
        for (int k = 0; k < 4; k++) // serie z karabinow
        {
            const float shell = fmod(t * 2.6f + k / 4.f + i * 0.13f, 1.f) * W * 0.6f;
            const Vector2f from(x + 1010 * size + shell, y + 45 * size - shell * 0.08f);
            drawPolygon(target, {from, from + Vector2f(46, -5), from + Vector2f(46, -1), from + Vector2f(0, 5)}, CREAM);
        }
        art.plane.draw(target, x, y, size);
    }
    drawBattlefield(target, art, 606);
}

// Rozbity talerz, na ktorym staje zolnierz
inline void drawFallenSaucer(RenderTarget &target, const StoryArt &story, float x, float y, float scale, float t)
{
    drawSmoke(target, story.board.smoke, x + 330 * scale, y - 110 * scale, t + 3);
    drawSaucer(target, story.board.saucer, x, y, scale, -9, t);
    drawFire(target, story.board.fire, x + 230 * scale, y + 30 * scale, 62 * scale, t);
    drawFire(target, story.board.fire, x - 260 * scale, y + 80 * scale, 50 * scale, t + 2);
}

// Sztandar nad rozbitym statkiem obcych
inline void drawBanner(RenderTarget &target, const StoryArt &story, int shot, float t, float)
{
    const EndingArt &art = endingArt();
    if (shot == 1)
    {
        // Sam sztandar na caly ekran
        Camera camera(target, W / 2, H / 2, 1 + 0.03f * t, t);
        drawWarSky(target, art);
        drawSoldier(target, art.soldier, W * 0.58f - t * 14, 1390 - t * 22, 1.12f, t);
        return;
    }
    Camera camera(target, W / 2, H / 2, shot == 0 ? 1.12f - 0.03f * t : 1.02f + 0.012f * t, t);
    if (shot == 0)
    {
        drawWarSky(target, art, Color(225, 190, 170));
        drawFallenSaucer(target, story, W * 0.6f, 430, 1.05f, t);
        drawTank(target, art, W * 0.05f + t * 60, 560, 0.42f, t);
        drawBattlefield(target, art, 600);
        return;
    }
    target.clear(CREAM);
    drawRays(target, W / 2, 300, 26, GOLD, t * 8);
    drawGlow(target, W / 2, 300, 520, Color(70, 30, 0));
    for (int side : {-1, 1})
        for (int i = 0; i < 2; i++)
            art.plane.drawMiddle(target, W / 2 + side * W * 0.36f - 60 + t * 34, 110 + i * 120 + (side > 0 ? 40 : 0), 0.26f);
    drawFallenSaucer(target, story, W / 2, 480, 1.1f, t);
    const float rise = 260 * (1 - easeOut(t / 0.35f));
    drawSoldier(target, art.soldier, W / 2 + 34, 500 + rise, 0.39f, t);
    drawBattlefield(target, art, 604);
}

// Salut na calej Ziemi: tlum, defilada i wszyscy razem pod gwiazda
inline void drawCelebration(RenderTarget &target, const StoryArt &story, int shot, float t, float)
{
    const EndingArt &art = endingArt();
    const BoardArt &board = story.board;
    const float cheer = fabs(sin(t * 5)) * 9;
    Camera camera(target, W / 2, H / 2, 1.02f, t, 1.5f);
    const float sky = max((W + 60) / board.cosmos.width(), (H + 60) / board.cosmos.height());
    if (shot == 0)
    {
        board.cosmos.draw(target, -30, -30, sky, Color(150, 150, 190));
        drawSearchlights(target, t);
        drawSalute(target, t, 290);
        // Tlum z plakatu Moora nad papierowym brzegiem
        const float top = 330 - cheer, scale = max(0.62f, (W + 80) / (story.march.width() - 300)), from = 40 + t * 45;
        drawPolygon(target, {{-40, top - 13}, {W + 40, top - 33}, {W + 40, H + 60}, {-40, H + 60}}, INK);
        drawPolygon(target, {{-40, top - 6}, {W + 40, top - 26}, {W + 40, H + 60}, {-40, H + 60}}, CREAM);
        VertexArray crowd(Quads);
        for (Vector2f place : {Vector2f(-40, top + 4), Vector2f(W + 40, top - 16), Vector2f(W + 40, BAND + 60), Vector2f(-40, BAND + 60)})
            crowd.append(Vertex(place, Vector2f(from + (place.x + 40) / scale, 8 + (place.y - top) / scale)));
        target.draw(crowd, &story.march.texture);
        drawConfetti(target, t + 1);
        return;
    }
    if (shot == 1)
    {
        drawEarthBelow(target, board, W / 2, 300, 1.3f);
        drawSalute(target, t + 1, 420);
        for (int i = 0; i < 5; i++) // klucz nad planeta
        {
            const float row = abs(i - 2);
            art.plane.drawMiddle(target, W * 0.1f + t * W * 0.26f - row * 170, 285 + (i - 2) * 105, 0.42f - row * 0.05f);
        }
        return;
    }
    target.clear(RED);
    drawRays(target, W / 2, 280, 26, DARK_RED, t * 10);
    drawGlow(target, W / 2, 280, 480, Color(110, 55, 10));
    drawSalute(target, t + 1, 260);
    const float glory = 1 + 0.03f * sin(t * 5);
    drawStar(target, W / 2, 280, 262 * glory, CREAM);
    drawStar(target, W / 2, 280, 244 * glory, GOLD);
    const float slide = 300 * (1 - easeOut(t / 0.45f)), people = W < 1300 ? 0.86f : 0.95f, crew = W < 1300 ? 0.62f : 0.72f;
    story.crew.draw(target, W + 4 - story.crew.width() * crew + slide, BAND + 40 - story.crew.height() * crew, crew);
    art.workers.draw(target, -6 - slide, BAND + 30 - 615 * people, people);
    drawConfetti(target, t + 2);
}

// Swit nad polem z pierwszego intra, a potem sztandar nad planeta
inline void drawPeace(RenderTarget &target, const StoryArt &story, int shot, float t, float)
{
    const EndingArt &art = endingArt();
    const BoardArt &board = story.board;
    if (shot == 0)
    {
        const float scale = max(0.6f, W / story.field.width()) * 1.02f;
        const float left = (W - story.field.width() * scale) / 2, top = BAND + 16 - story.field.height() * scale, horizon = top + 1110 * scale;
        Camera camera(target, W / 2, H / 2, 1 + 0.01f * t, t);
        story.field.draw(target, left, top, scale, Color(255, 236, 214));
        // Poranna zorza i slonce zza horyzontu
        const Color warm(190, 96, 26), none = Color::Black;
        VertexArray dawn(Quads);
        for (auto &edge : {make_pair(Vector2f(-40, horizon - 520), none), make_pair(Vector2f(W + 40, horizon - 520), none),
                           make_pair(Vector2f(W + 40, horizon), warm), make_pair(Vector2f(-40, horizon), warm)})
            dawn.append(Vertex(edge.first, edge.second));
        target.draw(dawn, BlendAdd);
        drawBlaze(target, W * 0.45f, horizon - 10 - t * 14, 420, Color(150, 100, 30), t * 6);
        drawGlow(target, W * 0.45f, horizon - 10 - t * 14, 260, Color(255, 190, 80));

        const Vector2f ship(W * 0.12f + t * W * 0.2f, 300 - t * 52);
        const Vector2f back(-0.94f, 0.26f * 900 / W);
        drawPolygon(target, {ship, ship + back * 900.f + Vector2f(-6, -14), ship + back * 900.f + Vector2f(6, 14)}, Color(CREAM.r, CREAM.g, CREAM.b, 110));
        drawRocket(target, story.rocket, ship.x, ship.y, 0.42f, 74, t);
        story.hand.draw(target, left + 1389.6f * scale, top + 906 * scale, scale);
        return;
    }
    if (shot == 1)
    {
        Camera camera(target, W / 2, H / 2, 1.02f + 0.015f * t, t);
        drawEarthBelow(target, board, W / 2, 210, 1.1f);
        const float way = t * 0.42f - 0.15f, a = (200 + way * 140) * DEGTORAD;
        for (int i = 0; i < 26; i++) // slad z gwiazdek po luku orbity
        {
            const float b = a - (i + 5) * 2.6f * DEGTORAD;
            drawStar(target, W / 2 + cos(b) * W * 0.42f, 590 + sin(b) * 470, 9 - i * 0.28f, i % 2 ? CREAM : GOLD);
        }
        const float x = W / 2 + cos(a) * W * 0.42f, y = 590 + sin(a) * 470;
        drawRocket(target, story.rocket, x, y, 0.4f, atan2(cos(a) * 470, -sin(a) * W * 0.42f) / DEGTORAD + 90, t);
        return;
    }
    Camera camera(target, W / 2, H / 2, 1.1f - 0.03f * t, t);
    target.clear(RED);
    drawRays(target, W / 2, 330, 26, DARK_RED, t * 9);
    drawGlow(target, W / 2, 330, 560, Color(130, 70, 12));
    drawSalute(target, t + 1.5f, 330);
    board.earth.draw(target, W / 2 - board.earth.width() * 0.62f, 440, 1.24f);
    drawSoldier(target, art.soldier, W / 2 + 32, 488, 0.365f, t);
    drawConfetti(target, t + 1);
}

const vector<Plate> ENDING = {
    {"ФРОНТ", "ВСЁ ДЛЯ ФРОНТА!\nВСЁ ДЛЯ ПОБЕДЫ!", "Everything for the front! Everything for victory!", drawFront, {2.4f, 4.6f}, &Sounds::launch},
    {"ЗНАМЯ", "ЗНАМЯ ПОБЕДЫ\nНАД ЛОГОВОМ ВРАГА!", "The banner of victory over the enemy's lair!", drawBanner, {1.8f, 4.0f}, &Sounds::hit},
    {"САЛЮТ", "НА ВСЕЙ ЗЕМЛЕ -\nПРАЗДНИК ПОБЕДЫ!", "The whole Earth celebrates the victory!", drawCelebration, {2.4f, 4.6f}, &Sounds::salvo},
    {"МИР", "ЧЕЛОВЕЧЕСТВО ПОБЕДИЛО.\nНЕБО СНОВА НАШЕ!", "Humanity has won. The sky is ours again!", drawPeace, {2.8f, 4.8f}, &Sounds::launch},
};
