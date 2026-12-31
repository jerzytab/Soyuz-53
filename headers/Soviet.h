#pragma once

// Wyglad gry: paleta, napisy i grafiki w stylu radzieckiego plakatu kosmicznego

#include "SFML/Graphics.hpp"
#include "Main.h"
#include <math.h>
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

// 0 -> 1 z lagodnym hamowaniem
inline float easeOut(float t)
{
    t = max(0.f, min(1.f, t));
    return 1 - (1 - t) * (1 - t) * (1 - t);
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
