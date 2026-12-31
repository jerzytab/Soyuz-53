#pragma once

// Wybor dowodcy: cztery plakaty obok siebie, a pod nimi opis wskazanego

#include "Commander.h"
#include <string>

using namespace std;
using namespace sf;

// Tekst zmniejszony tak, zeby zmiescil sie w room
inline void drawFitted(RenderTarget &target, const Font &font, const string &str, int size, float x, float y, float room, Color color, float align = 0)
{
    int fitted = size;
    for (; fitted > 9; fitted--)
    {
        Text text(utf8(str), font, fitted);
        text.setStyle(Text::Bold);
        if (text.getLocalBounds().width <= room)
            break;
    }
    drawLabel(target, font, str, fitted, x, y + (size - fitted) * 0.6f, color, align);
}

// Plakat dowodcy szerokosci w; wskazany stoi wyzej i ma zlota ramke
inline void drawCommanderPoster(RenderTarget &target, const Font &font, const CommanderArt &art, int number, float x, float w, bool active, float t)
{
    const Commander &who = COMMANDERS[number];
    const float y = active ? 122 : 136, h = 326, band = 58;
    const float edge = active ? 7 : 4;
    drawPolygon(target, {{x - edge - 4, y - edge - 4}, {x + w + edge + 4, y - edge - 4}, {x + w + edge + 4, y + h + edge + 4}, {x - edge - 4, y + h + edge + 4}}, INK);
    drawPolygon(target, {{x - edge, y - edge}, {x + w + edge, y - edge}, {x + w + edge, y + h + edge}, {x - edge, y + h + edge}}, active ? GOLD : CREAM);
    drawPolygon(target, {{x, y}, {x + w, y}, {x + w, y + h}, {x, y + h}}, who.color);

    // Promienie przyciete do plakatu
    const float cx = x + w / 2, cy = y + 150, turn = active ? t * 6 : 0;
    VertexArray rays(Triangles);
    const int steps = 96;
    auto onEdge = [&](int step)
    {
        const float a = (step * 360.f / steps + turn) * DEGTORAD, c = cos(a), s = sin(a);
        const float toSide = c > 0 ? (x + w - cx) / c : c < 0 ? (x - cx) / c : 1e9f;
        const float toEnd = s > 0 ? (y + h - cy) / s : s < 0 ? (y - cy) / s : 1e9f;
        const float reach = min(toSide, toEnd);
        return Vector2f(cx + c * reach, cy + s * reach);
    };
    const Color ray(CREAM.r, CREAM.g, CREAM.b, 58);
    for (int i = 0; i < steps; i++)
        if (i / 4 % 2 == 0)
            for (Vector2f point : {Vector2f(cx, cy), onEdge(i), onEdge(i + 1)})
                rays.append(Vertex(point, ray));
    target.draw(rays);

    // Na oryginalach postacie sie zaslaniaja, wiec brakujaca czesc chowa sie za brzegiem plakatu
    const Poster &portrait = art.portraits[number];
    const float scale = min(w * 0.94f / min<float>(who.face.width, portrait.width()), (h - band - 8) / portrait.height());
    const float left = who.edge > 0 ? w - portrait.width() * scale : who.edge < 0 ? 0 : w / 2 - (who.face.left + who.face.width / 2.f) * scale;
    const float cut = max(0.f, -left / scale), shown = min(portrait.width() - cut, (w - max(0.f, left)) / scale);
    Sprite sprite(portrait.texture, IntRect(cut, 0, shown, portrait.height()));
    sprite.setScale(scale, scale);
    sprite.setPosition(x + max(0.f, left), y + h - band - portrait.height() * scale + 6);
    target.draw(sprite);
    if (!active)
        drawPolygon(target, {{x, y}, {x + w, y}, {x + w, y + h}, {x, y + h}}, Color(INK.r, INK.g, INK.b, 120));

    drawPolygon(target, {{x, y + h - band}, {x + w, y + h - band - 8}, {x + w, y + h}, {x, y + h}}, INK);
    drawFitted(target, font, who.name, 32, cx, y + h - band + 1, w - 20, active ? GOLD : SAND, 0.5f);
    drawLabel(target, font, who.english, 14, cx, y + h - 20, active ? CREAM : SAND, 0.5f);
}

inline void drawCommanders(RenderTarget &target, const Font &font, const CommanderArt &art, int selected, float t)
{
    const float w = target.getView().getSize().x, h = target.getView().getSize().y;
    target.clear(RED);
    drawRays(target, w / 2, 290, 24, DARK_RED, t * 3);

    drawPolygon(target, {{-20, -20}, {w + 20, -20}, {w + 20, 88}, {-20, 104}}, INK);
    drawPolygon(target, {{-20, -20}, {w + 20, -20}, {w + 20, 80}, {-20, 96}}, CREAM);
    drawStar(target, 58, 46, 28, RED);
    drawLabel(target, font, "КОМАНДИР", 46, 104, 16, DARK_RED);
    drawLabel(target, font, "CHOOSE A COMMANDER", 18, w - 44, 32, INK, 1);

    // Na bardzo szerokim ekranie plakaty zostaja na srodku
    const float gap = 30, room = min(w - 88, 1240.f), poster = (room - gap * (COMMANDER_COUNT - 1)) / COMMANDER_COUNT, from = (w - room) / 2;
    for (int i = 0; i < COMMANDER_COUNT; i++)
        if (i != selected)
            drawCommanderPoster(target, font, art, i, from + i * (poster + gap), poster, false, t);
    drawCommanderPoster(target, font, art, selected, from + selected * (poster + gap), poster, true, t);

    const Commander &who = COMMANDERS[selected];
    drawPolygon(target, {{-20, 490}, {w + 20, 478}, {w + 20, h + 20}, {-20, h + 20}}, INK);
    drawPolygon(target, {{-20, 497}, {w + 20, 485}, {w + 20, h + 20}, {-20, h + 20}}, CREAM);
    const pair<string, const char *const *> rows[] = {
        {"ОГОНЬ", who.shot}, {"КОРАБЛЬ", who.trait}, {string("«") + who.attackName + "»", who.superText}};
    const float words = from + 156, stats = from + room - 260;
    for (int i = 0; i < 3; i++)
    {
        const float y = 512 + i * 55;
        drawFitted(target, font, rows[i].first, 20, from, y + 4, 144, RED);
        drawFitted(target, font, rows[i].second[0], 22, words, y, stats - words - 24, INK);
        drawFitted(target, font, rows[i].second[1], 15, words, y + 28, stats - words - 24, DARK_RED);
    }
    const char *names[] = {"СИЛА", "ДАЛЬНОСТЬ", "СКОРОСТЬ", "ЗАЩИТА"};
    for (int i = 0; i < 4; i++)
    {
        const float y = 514 + i * 40;
        drawFitted(target, font, names[i], 18, stats, y, 112, INK);
        for (int star = 0; star < 5; star++)
            drawStar(target, stats + 132 + star * 30, y + 12, 14, star < who.stars[i] ? RED : SAND);
    }
    drawLabel(target, font, "ESC - НАЗАД", 18, from, 684, DARK_RED);
    drawLabel(target, font, "ENTER - ПОЛЕТЕЛИ!", 18, from + room, 684, DARK_RED, 1);
}
