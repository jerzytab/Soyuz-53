#pragma once

// Statek obcych z intra i walki: talerz ze smigla i spadochronu oraz snop swiatla

#include "Poster.h"

using namespace std;
using namespace sf;

// Kropkowany snop swiatla z plakatu "Dobrolot", od punktu do ziemi
inline void drawBeam(RenderTarget &target, const Poster &beam, float x, float y, float ground, float half, float t)
{
    Color top(255, 255, 255, 120), bottom(255, 255, 255, 190 + 50 * sin(t * 9));
    const int strips = 16; // waskie paski, zeby faktura sie nie wykrzywiala
    VertexArray light(Triangles);
    for (int i = 0; i < strips; i++)
    {
        float y0 = y + (ground - y) * i / strips, y1 = y + (ground - y) * (i + 1) / strips;
        float w0 = 14 + (half - 14) * i / strips, w1 = 14 + (half - 14) * (i + 1) / strips;
        auto shade = [&](float k) { Color c = top; c.a = top.a + (bottom.a - top.a) * k; return c; };
        auto corner = [&](float px, float py, float k)
        {
            return Vertex(Vector2f(px, py), shade(k), Vector2f(120 + (px - x) * 0.9f, 40 + (py - y) * 0.9f - t * 90));
        };
        Vertex a = corner(x - w0, y0, float(i) / strips), b = corner(x + w0, y0, float(i) / strips);
        Vertex c = corner(x - w1, y1, float(i + 1) / strips), d = corner(x + w1, y1, float(i + 1) / strips);
        for (const Vertex &v : {a, b, c, b, c, d})
            light.append(v);
    }
    target.draw(light, &beam.texture);
    for (float side : {-1.f, -0.35f, 0.35f, 1.f})
        drawPolygon(target, {{x + side * 14 - 1, y}, {x + side * 14 + 1, y}, {x + side * half + 2, ground}, {x + side * half - 2, ground}}, CREAM);
}

inline void drawSaucer(RenderTarget &target, const Poster &saucer, float x, float y, float scale, float tilt, float t,
                       Color tint = Color::White)
{
    Sprite ship(saucer.texture);
    ship.setOrigin(saucer.width() / 2, saucer.height() / 2);
    ship.setPosition(x, y);
    ship.setScale(scale, scale);
    ship.setRotation(tilt);
    ship.setColor(tint);
    target.draw(ship);

    const float k = scale / 0.62f;
    Transform turn;
    turn.rotate(tilt, x, y);
    for (int i = -3; i <= 3; i++) // swiatla biegnace po krawedzi
        if ((int(t * 9) + i + 3) % 3 == 0)
        {
            Vector2f lamp = turn.transformPoint(x + i * 58 * k, y + (34 + 27 * sqrt(1 - i * i / 12.5f)) * k);
            drawGlow(target, lamp.x, lamp.y, 22 * k, Color(255, 200, 90));
        }
}
