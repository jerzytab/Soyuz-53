#pragma once

// Wyglad gry: paleta, napisy i grafiki w stylu radzieckiego plakatu kosmicznego

#include "SFML/Graphics.hpp"
#include "Main.h"
#include <math.h>
#include <random>
#include <string>

using namespace std;
using namespace sf;

const Color RED(196, 30, 24);
const Color DARK_RED(138, 16, 18);
const Color CREAM(243, 228, 194);
const Color SAND(228, 203, 152);
const Color GOLD(244, 184, 52);
const Color NAVY(9, 20, 48);
const Color INK(30, 18, 18);

const ContextSettings SMOOTH_EDGES(0, 0, 4); // antyaliasing x4

// Jedyna czcionka w projekcie, ktora ma cyrylice i cyfry
const char *const SOVIET_FONT = "fonts/Montserrat-Italic.otf";

inline String utf8(const string &s)
{
    return String::fromUtf8(s.begin(), s.end());
}

// align: 0 - x to lewa krawedz, 0.5 - srodek, 1 - prawa krawedz
inline void drawText(RenderTarget &target, const Font &font, const String &str, int size,
                     float x, float y, Color color, float align = 0)
{
    Text text(str, font, size);
    text.setStyle(Text::Bold);
    text.setFillColor(color);
    if (size >= 40) // naglowki grube jak na plakacie
    {
        text.setOutlineColor(color);
        text.setOutlineThickness(size / 32.f);
    }
    FloatRect box = text.getLocalBounds();
    text.setPosition(x - box.left - box.width * align, y);
    target.draw(text);
}

inline void drawLabel(RenderTarget &target, const Font &font, const string &str, int size,
                      float x, float y, Color color, float align = 0)
{
    drawText(target, font, utf8(str), size, x, y, color, align);
}

inline void drawPolygon(RenderTarget &target, const vector<Vector2f> &points, Color color)
{
    ConvexShape shape(points.size());
    for (size_t i = 0; i < points.size(); i++)
        shape.setPoint(i, points[i]);
    shape.setFillColor(color);
    target.draw(shape);
}

inline void drawStar(RenderTarget &target, float x, float y, float r, Color color)
{
    VertexArray star(TriangleFan);
    star.append(Vertex(Vector2f(x, y), color));
    for (int i = 0; i <= 10; i++)
    {
        float a = (i * 36 - 90) * DEGTORAD;
        float len = i % 2 ? r * 0.382f : r;
        star.append(Vertex(Vector2f(x + cos(a) * len, y + sin(a) * len), color));
    }
    target.draw(star);
}

inline void drawRays(RenderTarget &target, float x, float y, int count, Color color, float turn = 0)
{
    const float length = 2000;
    VertexArray rays(Triangles);
    for (int i = 0; i < count; i++)
    {
        float a = (turn + i * 360.f / count) * DEGTORAD;
        float b = (turn + (i + 0.5f) * 360.f / count) * DEGTORAD;
        rays.append(Vertex(Vector2f(x, y), color));
        rays.append(Vertex(Vector2f(x + cos(a) * length, y + sin(a) * length), color));
        rays.append(Vertex(Vector2f(x + cos(b) * length, y + sin(b) * length), color));
    }
    target.draw(rays);
}

inline Texture finishTexture(RenderTexture &canvas)
{
    canvas.display();
    Texture texture = canvas.getTexture();
    texture.setSmooth(true);
    texture.generateMipmap();
    return texture;
}

// Grafiki sa rysowane wieksze niz w grze, zeby po zmniejszeniu byly gladkie

inline Texture makeRocket()
{
    RenderTexture canvas;
    canvas.create(160, 240);
    canvas.clear(Color::Transparent);
    drawPolygon(canvas, {{54, 125}, {12, 212}, {12, 236}, {60, 202}}, RED);
    drawPolygon(canvas, {{106, 125}, {148, 212}, {148, 236}, {100, 202}}, DARK_RED);
    drawPolygon(canvas, {{80, 4}, {96, 48}, {108, 96}, {108, 178}, {97, 208}, {63, 208}, {52, 178}, {52, 96}, {64, 48}}, CREAM);
    drawPolygon(canvas, {{80, 4}, {96, 48}, {108, 96}, {108, 178}, {97, 208}, {86, 208}, {90, 100}}, SAND);
    drawPolygon(canvas, {{80, 4}, {96, 48}, {64, 48}}, RED);
    drawPolygon(canvas, {{74, 160}, {86, 160}, {87, 236}, {73, 236}}, RED);
    drawStar(canvas, 80, 112, 24, RED);
    return finishTexture(canvas);
}

inline Texture makeRock(int seed)
{
    const int points = 11;
    mt19937 random(seed);
    vector<Vector2f> edge;
    for (int i = 0; i < points; i++)
    {
        float a = i * 360.f / points * DEGTORAD;
        float r = (i % 2 ? 72 : 96) + random() % 26;
        edge.push_back(Vector2f(cos(a) * r, sin(a) * r));
    }

    RenderTexture canvas;
    canvas.create(256, 256);
    canvas.clear(Color::Transparent);
    const Vector2f middle(128, 128);
    for (float scale : {1.f, 0.93f}) // najpierw obrys, potem kamien
        for (int i = 0; i < points; i++)
        {
            Vector2f a = edge[i], b = edge[(i + 1) % points];
            // Swiatlo pada z lewej od gory
            float light = -(a.x + b.x + a.y + b.y) / 340.f * 0.5f + 0.5f;
            light = max(0.f, min(1.f, light));
            Color tone(62 + 122 * light, 62 + 108 * light, 74 + 78 * light);
            drawPolygon(canvas, {middle, middle + a * scale, middle + b * scale}, scale == 1 ? INK : tone);
        }
    for (int i = 0; i < 3; i++)
    {
        CircleShape crater(9 + random() % 11);
        crater.setOrigin(crater.getRadius(), crater.getRadius());
        float a = (i * 120 + random() % 60) * DEGTORAD;
        crater.setPosition(middle + Vector2f(cos(a) * 50, sin(a) * 50));
        crater.setFillColor(Color(54, 52, 64));
        canvas.draw(crater);
    }
    return finishTexture(canvas);
}

inline Texture makeStarBullet()
{
    RenderTexture canvas;
    canvas.create(80, 80);
    canvas.clear(Color::Transparent);
    drawStar(canvas, 40, 42, 40, RED);
    drawStar(canvas, 40, 42, 27, GOLD);
    return finishTexture(canvas);
}

inline Texture makeSpace()
{
    RenderTexture canvas;
    canvas.create(W, H);
    canvas.clear(NAVY);

    const Color bottom(18, 52, 98);
    VertexArray sky(Quads);
    sky.append(Vertex(Vector2f(0, 0), NAVY));
    sky.append(Vertex(Vector2f(W, 0), NAVY));
    sky.append(Vertex(Vector2f(W, H), bottom));
    sky.append(Vertex(Vector2f(0, H), bottom));
    canvas.draw(sky);
    drawRays(canvas, W - 250, 900, 36, Color(120, 170, 220, 14));

    mt19937 random(53);
    for (int i = 0; i < W / 9; i++)
    {
        float x = random() % int(W), y = random() % H, r = 0.8f + random() % 10 / 10.f;
        Color color = CREAM;
        color.a = 70 + random() % 90;
        if (i % 13 == 0) // iskry jak na plakacie w menu
        {
            r *= 6;
            drawPolygon(canvas, {{x, y - r}, {x + r / 6, y}, {x, y + r}, {x - r / 6, y}}, color);
            drawPolygon(canvas, {{x - r, y}, {x, y - r / 6}, {x + r, y}, {x, y + r / 6}}, color);
            continue;
        }
        CircleShape dot(r);
        dot.setPosition(x, y);
        dot.setFillColor(color);
        canvas.draw(dot);
    }

    CircleShape earth(620, 120);
    earth.setOrigin(620, 620);
    earth.setPosition(W - 250, 1290);
    earth.setFillColor(Color(22, 66, 112));
    earth.setOutlineThickness(5);
    earth.setOutlineColor(Color(86, 140, 176));
    canvas.draw(earth);
    return finishTexture(canvas);
}

// Plomien z dyszy rakiety; angle jak w Entity
inline void drawFlame(RenderTarget &target, float x, float y, float angle)
{
    Transform place;
    place.translate(x, y).rotate(angle);
    float tail = 48 + rand() % 14;
    for (float scale : {1.f, 0.55f})
        drawPolygon(target, {place.transformPoint(-24, -7 * scale),
                             place.transformPoint(-24 - (tail - 24) * scale, 0),
                             place.transformPoint(-24, 7 * scale)}, scale == 1 ? RED : GOLD);
}

inline void drawHud(RenderTarget &target, const Font &font, int score, int hull, bool danger)
{
    drawPolygon(target, {{0, 0}, {560, 0}, {536, 46}, {0, 46}}, RED);
    drawPolygon(target, {{0, 46}, {536, 46}, {534, 50}, {0, 50}}, GOLD);
    drawStar(target, 26, 24, 15, GOLD);
    drawLabel(target, font, "СЧЁТ " + to_string(score), 24, 52, 7, CREAM);
    drawLabel(target, font, "КОРПУС", 24, 218, 7, CREAM);

    for (int i = 0; i < 10; i++)
    {
        RectangleShape cell(Vector2f(9, 22));
        cell.setPosition(350 + i * 12, 12);
        cell.setFillColor(hull > i * 10 ? (danger ? GOLD : CREAM) : DARK_RED);
        target.draw(cell);
    }
    drawLabel(target, font, to_string(hull) + "%", 20, 476, 10, danger ? GOLD : CREAM);
}

// 0 -> 1 z lagodnym hamowaniem
inline float easeOut(float t)
{
    t = max(0.f, min(1.f, t));
    return 1 - (1 - t) * (1 - t) * (1 - t);
}

// time: sekundy od konca gry; wstega wjezdza z lewej, potem pojawia sie reszta
inline void drawGameOver(RenderTarget &target, const Font &font, int score, int place, float time)
{
    float x = -W * (1 - easeOut((time - 0.4f) / 0.7f));
    float stars = easeOut((time - 0.9f) / 0.4f);

    RectangleShape shade(Vector2f(W, H));
    shade.setFillColor(Color(9, 14, 34, 200 * easeOut(time / 0.8f)));
    target.draw(shade);

    drawPolygon(target, {{x, 250}, {x + W, 190}, {x + W, 400}, {x, 460}}, RED);
    drawPolygon(target, {{x, 460}, {x + W, 400}, {x + W, 410}, {x, 470}}, GOLD);
    drawLabel(target, font, "КОНЕЦ ИГРЫ", 100, x + W / 2, 245, CREAM, 0.5);
    drawLabel(target, font, "GAME OVER", 24, x + W / 2, 365, CREAM, 0.5);
    drawStar(target, W / 2, 130, 60 * stars, RED);
    if (time < 1.1f)
        return;

    drawLabel(target, font, "СЧЁТ: " + to_string(score), 54, W / 2, 490, CREAM, 0.5);
    if (place == 1)
        drawLabel(target, font, "НОВЫЙ РЕКОРД!", 40, W / 2, 570, GOLD, 0.5);
    else if (place > 1)
        drawLabel(target, font, "МЕСТО В ТАБЛИЦЕ: " + to_string(place), 34, W / 2, 575, GOLD, 0.5);
    drawLabel(target, font, "ENTER - МЕНЮ", 24, W / 2, 690, CREAM, 0.5);
}

// Tlo ekranow poza menu: jasny papier, promienie i czerwony naglowek
inline void drawPaper(RenderTarget &target, const Font &font, const string &title, const string &subtitle)
{
    const float w = target.getView().getSize().x;
    target.clear(CREAM);
    drawRays(target, w - 205, 330, 24, SAND);
    drawPolygon(target, {{0, 0}, {w, 0}, {w, 70}, {0, 120}}, RED);
    drawPolygon(target, {{0, 120}, {w, 70}, {w, 77}, {0, 127}}, GOLD);
    drawStar(target, 55, 52, 32, GOLD);
    drawLabel(target, font, title, 50, 105, 18, CREAM);
    drawLabel(target, font, subtitle, 22, w - 30, 22, CREAM, 1);
    drawLabel(target, font, "ESC - НАЗАД", 20, 50, 675, DARK_RED);
}
