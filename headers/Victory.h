#pragma once

// Zakonczenie po zestrzeleniu statku obcych: wybuch zalewa ekran, a za nim plakat zwyciestwa

#include "Board.h"
#include <math.h>
#include <string>

using namespace std;
using namespace sf;

const float VICTORY_BLAST = 0.55f; // tyle rosnie wybuch, zanim odsloni plakat
// Litery wbijaja sie w takt siedmiu uderzen fanfary (Sounds.h)
const float VICTORY_BEATS[7] = {0, 0.2f, 0.4f, 0.8f, 1.2f, 1.7f, 1.9f};
const float VICTORY_FINALE = 1.9f;

// Uderzenie: 1 w chwili beat, szybko gasnie
inline float thump(float t, float beat, float length)
{
    return t < beat ? 0 : max(0.f, 1 - (t - beat) / length);
}

inline void drawBlast(RenderTarget &target, float x, float y, float t)
{
    const Color colors[] = {INK, RED, GOLD, CREAM};
    for (int layer = 0; layer < 4; layer++)
    {
        float grow = max(0.f, t - layer * 0.06f) / (VICTORY_BLAST - 0.18f);
        float r = grow * grow * W * 1.9f;
        const int corners = 36;
        VertexArray star(TriangleFan);
        star.append(Vertex(Vector2f(x, y), colors[layer]));
        for (int i = 0; i <= corners; i++)
        {
            float a = i * 6.2831853f / corners + layer * 0.12f, length = r * (i % 2 ? 0.72f : 1);
            star.append(Vertex(Vector2f(x + cos(a) * length, y + sin(a) * length), colors[layer]));
        }
        target.draw(star);
    }
}

// Salut: rozchodzace sie promienie zakonczone gwiazdkami; age 0-1
inline void drawFirework(RenderTarget &target, float x, float y, float r, float age, Color color)
{
    const float reach = r * easeOut(age * 1.6f), tail = r * easeOut(age * 1.6f - 0.35f), fall = age * age * 50;
    color.a = 255 * min(1.f, (1 - age) * 2.5f);
    for (int i = 0; i < 14; i++)
    {
        float a = i * 6.2831853f / 14 + x, k = i % 2 ? 0.66f : 1;
        Vector2f dir(cos(a), sin(a)), side(-dir.y * 3, dir.x * 3), end(x + dir.x * reach * k, y + dir.y * reach * k + fall);
        Vector2f start(x + dir.x * tail * k, y + dir.y * tail * k + fall * 0.6f);
        drawPolygon(target, {start, end - side, end + side}, color);
        drawStar(target, end.x, end.y, 9 * k * (1.2f - age), color);
    }
}

// Papierowe gwiazdki i skrawki spadajace na cala plansze
inline void drawConfetti(RenderTarget &target, float t)
{
    const Color colors[] = {GOLD, CREAM, RED, NAVY};
    for (int i = 0; i < 70; i++)
    {
        float speed = 90 + i * 37 % 90, y = fmod(i * 97.f + t * speed, H + 60) - 30;
        if (y > t * speed + 0.f && t * speed < H) // na poczatku nie wisza w powietrzu
            continue;
        float x = fmod(i * 211.f, W) + sin(t * 2 + i) * 22, flat = fabs(sin(t * 4 + i * 1.7f)); // obraca sie w locie
        if (i % 3 == 0)
            drawStar(target, x, y, 8, colors[i % 4]);
        else
            drawPolygon(target, {{x - 6, y - 7 * flat}, {x + 6, y - 5 * flat}, {x + 6, y + 7 * flat}, {x - 6, y + 5 * flat}}, colors[i % 4]);
    }
}

// Litery wbijaja sie po kolei, kazda wielka i zmniejszajaca sie do swojego miejsca
inline void drawBeatTitle(RenderTarget &target, const Font &font, const string &title, float x, float y, float width, float t)
{
    const String text = utf8(title);
    unsigned size = 200;
    auto measure = [&]
    {
        float sum = 0;
        for (Uint32 letter : text)
            sum += font.getGlyph(letter, size, true).advance;
        return sum;
    };
    size = min(170.f, size * width / measure());

    float left = x + (width - measure()) / 2;
    for (size_t i = 0; i < text.getSize(); i++)
    {
        float advance = font.getGlyph(text[i], size, true).advance, since = t - VICTORY_BEATS[min<size_t>(i, 6)];
        if (since >= 0)
        {
            float beat = 1 + 0.05f * fabs(sin(t * 4 - i * 0.5f)) * (t > VICTORY_FINALE + 0.4f); // potem faluje
            float scale = beat * (1 + 1.8f * (1 - easeOut(since / 0.16f)));
            Text letter(String(text[i]), font, size);
            letter.setStyle(Text::Bold | Text::Italic);
            letter.setOrigin(advance / 2, size * 0.62f);
            letter.setScale(scale, scale);
            letter.setOutlineThickness(size / 26.f);
            for (float shadow : {7.f, 0.f})
            {
                letter.setPosition(left + advance / 2 + shadow, y + shadow);
                letter.setFillColor(shadow > 0 ? INK : CREAM);
                letter.setOutlineColor(shadow > 0 ? INK : CREAM);
                target.draw(letter);
            }
        }
        left += advance;
    }
}

inline void drawVictoryPoster(RenderTarget &target, const Font &font, const BoardArt &art, int score, int place, float t)
{
    float punch = 0; // kazda litera wstrzasa plakatem, final najmocniej
    for (float beat : VICTORY_BEATS)
        punch = max(punch, thump(t, beat, 0.25f) * (beat == VICTORY_FINALE ? 18 : 8));
    Camera camera(target, W / 2, H / 2, 1.04f + 0.0025f * punch, t, 1 + punch);

    const float heroX = W * 0.775f, starY = 330;
    target.clear(RED);
    drawRays(target, heroX, starY, 24, DARK_RED, t * 9);

    const Color salute[] = {GOLD, CREAM, Color(244, 120, 60)};
    for (int i = 0; i < 6; i++)
    {
        float clock = t - 0.4f - i * 0.37f, cycle = 2.2f;
        if (clock < 0)
            continue;
        int round = clock / cycle;
        float px = fmod((i * 0.37f + round * 0.23f), 1.f) * W, py = 60 + (i * 83 + round * 57) % 300;
        drawFirework(target, px, py, 150 + i % 3 * 40, fmod(clock, cycle) / cycle, salute[i % 3]);
    }

    // Defilada: klucz bombowcow leci nad plakatem
    float flight = fmod(t * 0.13f + 0.1f, 1.45f), plane = 0.23f;
    for (int i = 0; i < 3; i++)
        art.bomber.draw(target, W + 60 - flight * (W + 900) + (i ? 250 : 0), 18 + (i == 1 ? -62 : i == 2 ? 74 : 0) + sin(t * 2 + i) * 4, plane);

    // Zlota gwiazda pulsuje za bohaterem
    float glory = easeOut(t / 0.4f) * (1 + 0.03f * sin(t * 4) + 0.006f * punch);
    drawGlow(target, heroX, starY, 520, Color(120, 60, 10));
    drawStar(target, heroX, starY, 372 * glory, INK);
    drawStar(target, heroX, starY, 358 * glory, CREAM);
    drawStar(target, heroX, starY, 336 * glory, GOLD);

    // Kosmonauta wyskakuje zza wraku i podnosi rece w rytm
    const float size = 0.6f, rise = 700 * (1 - easeOut((t - 0.15f) / 0.45f)), cheer = fabs(sin(t * 3.2f)) * 12;
    art.hero.draw(target, heroX - art.hero.width() * size / 2 - 8, 22 + rise - cheer, size);

    // Pokonana maska i rozbity talerz pod jego nogami
    const float drop = 500 * (1 - easeOut((t - 0.05f) / 0.35f));
    art.mask.drawMiddle(target, heroX - 190, 585 + drop, 0.4f, -68);
    Sprite disc(art.saucer.texture, IntRect(0, 180, art.saucer.width(), art.saucer.height() - 180));
    disc.setOrigin(art.saucer.width() / 2, 60);
    disc.setPosition(heroX + 40, 640 + drop);
    disc.setScale(0.72f, 0.72f);
    disc.setRotation(9);
    target.draw(disc);
    drawFire(target, art.fire, heroX + 205, 655 + drop, 46, t);
    drawFire(target, art.fire, heroX - 60, 634 + drop, 34, t + 2);

    // Wiwatujacy tlum podskakuje
    const float top = 668 + 200 * (1 - easeOut((t - 0.3f) / 0.5f)) - fabs(sin(t * 3.2f)) * 7;
    const float scale = max(0.5f, (W + 80) / (art.march.width() - 100));
    drawPolygon(target, {{-40, top - 10}, {W + 40, top - 26}, {W + 40, H + 60}, {-40, H + 60}}, INK);
    drawPolygon(target, {{-40, top - 4}, {W + 40, top - 20}, {W + 40, H + 60}, {-40, H + 60}}, CREAM);
    VertexArray crowd(Quads);
    const float shift = 20 + min(t * 14, art.march.width() - (W + 80) / scale - 40);
    for (Vector2f corner : {Vector2f(-40, top + 4), Vector2f(W + 40, top - 12), Vector2f(W + 40, H + 50), Vector2f(-40, H + 50)})
        crowd.append(Vertex(corner, Vector2f(shift + (corner.x + 40) / scale, 60 + (corner.y - top) / scale)));
    target.draw(crowd, &art.march.texture);

    drawConfetti(target, t);

    const float edge = W * 0.56f, slide = -W * (1 - easeOut(t / 0.14f));
    drawPolygon(target, {{slide - 40, 168}, {slide + edge + 8, 132}, {slide + edge - 28, 366}, {slide - 40, 396}}, INK);
    drawPolygon(target, {{slide - 40, 176}, {slide + edge, 141}, {slide + edge - 34, 358}, {slide - 40, 388}}, RED);
    drawPolygon(target, {{slide - 40, 372}, {slide + edge - 32, 342}, {slide + edge - 34, 358}, {slide - 40, 388}}, GOLD);
    drawBeatTitle(target, font, "ПОБЕДА!", 34, 258, edge - 104, t);
    if (t < VICTORY_FINALE + 0.3f)
        return;

    // Wynik nabija sie jak na liczniku
    const float x = W * 0.27f, rows = -W * (1 - easeOut((t - VICTORY_FINALE - 0.3f) / 0.25f));
    drawPolygon(target, {{rows - 40, 410}, {rows + edge - 70, 390}, {rows + edge - 100, 590}, {rows - 40, 606}}, INK);
    drawPolygon(target, {{rows - 40, 417}, {rows + edge - 78, 398}, {rows + edge - 106, 583}, {rows - 40, 598}}, CREAM);
    drawLabel(target, font, "ЗВЕЗДА 1953 ГОДА ПОВЕРЖЕНА!", 24, rows + x, 412, INK, 0.5);
    drawLabel(target, font, "Victory! The star of 1953 is defeated!", 15, rows + x, 446, DARK_RED, 0.5);
    int counted = score * easeOut((t - VICTORY_FINALE - 0.5f) / 1.1f);
    drawLabel(target, font, "СЧЁТ: " + to_string(counted / 10 * 10), 58, rows + x, 468, RED, 0.5);
    drawLabel(target, font, "ENTER - МЕНЮ", 18, rows + x, 552, INK, 0.5);

    const float stamped = t - VICTORY_FINALE - 1.8f;
    if (place == 0 || stamped < 0)
        return;
    // Pieczatka z miejscem w tabeli
    const View normal = target.getView();
    View view = normal;
    const Vector2f stamp(W * 0.37f, 610);
    float slam = 1 + 2 * (1 - easeOut(stamped / 0.15f));
    view.setCenter(stamp + (normal.getCenter() - stamp) / slam);
    view.setSize(normal.getSize() / slam);
    view.rotate(6);
    target.setView(view);
    for (float grow : {7.f, 0.f})
        drawPolygon(target, {{stamp.x - 190 - grow, stamp.y - 34 - grow}, {stamp.x + 190 + grow, stamp.y - 34 - grow},
                             {stamp.x + 180 + grow, stamp.y + 34 + grow}, {stamp.x - 200 - grow, stamp.y + 34 + grow}}, grow > 0 ? INK : GOLD);
    drawLabel(target, font, place == 1 ? "НОВЫЙ РЕКОРД!" : "МЕСТО В ТАБЛИЦЕ: " + to_string(place), place == 1 ? 34 : 26,
              stamp.x - 5, stamp.y - (place == 1 ? 24 : 19), DARK_RED, 0.5);
    target.setView(normal);
}

// time: sekundy od zniszczenia; blastX: gdzie spadl statek obcych
inline void drawVictory(RenderTarget &target, const Font &font, const BoardArt &art, int score, int place, float blastX, float time)
{
    const float t = time - VICTORY_BLAST;
    if (t < 0)
    {
        drawBlast(target, blastX, H - 60, time);
        return;
    }
    drawVictoryPoster(target, font, art, score, place, t);
    if (t < 0.3f) // blysk po wybuchu
        drawPolygon(target, {{-20, -20}, {W + 20, -20}, {W + 20, H + 20}, {-20, H + 20}}, Color(CREAM.r, CREAM.g, CREAM.b, 255 * (1 - t / 0.3f)));
}
