#pragma once

// Wyglad rozgrywki: kolaz z tych samych plakatow co intro. Wycinki leza w images/game

#include "Poster.h"
#include <string>
#include <vector>

using namespace std;
using namespace sf;

struct BoardArt
{
    Poster cosmos{"game/cosmos.jpg"}, earth{"game/earth.png"}, sputnik{"game/sputnik.png"};
    Poster ship{"game/ship.png"}, bullet{"game/bullet.png"};
    Poster rocks[3] = {{"game/rock1.png"}, {"game/rock2.png"}, {"game/rock3.png"}};
    Poster crew{"intro/crew.png"}, pilots{"intro/pilots.png"};
    Poster mask{"game/mask.png"}, bones{"game/bones.png"}, smoke{"game/smoke.png"}; // koniec gry
    Poster wreckNose{"game/wreck_nose.png"}, wreckTail{"game/wreck_tail.png"}, wreckFin{"game/wreck_fin.png"};
    Poster saucer{"game/saucer.png"}, beam{"intro/beam.jpg", true}, bolt{"game/bolt.png"};
    Poster minions[3] = {{"game/scout.png"}, {"game/hunter.png"}, {"game/mine.png"}}; // kolejnosc jak w MinionKind
    Poster heroes{"game/heroes.png"}, march{"intro/march.jpg"}; // zwyciestwo
};

// Tlo wystaje poza plansze o margin, zeby wstrzas nie odslanial brzegu; t - sekundy od startu
inline void drawCosmos(RenderTarget &target, const BoardArt &art, float margin, float t)
{
    float scale = max((W + 2 * margin) / art.cosmos.width(), (H + 2 * margin) / art.cosmos.height());
    art.cosmos.draw(target, -margin, -margin, scale);
    // Sputnik okraza Ziemie: powoli przecina niebo na ukos i wraca po minucie
    float way = fmod(t / 60 + 0.45f, 1.f);
    art.sputnik.draw(target, -260 + way * (W + 300), H * 0.62f - way * H * 0.75f, 0.6f, Color(125, 145, 170));
    art.earth.draw(target, W - 600, H - 300, 0.85f, Color(165, 175, 190));
}

// Plomien z dyszy rakiety; angle jak w Entity
inline void drawFlame(RenderTarget &target, float x, float y, float angle)
{
    Transform place;
    place.translate(x, y).rotate(angle);
    Vector2f nozzle = place.transformPoint(-42, 0);
    drawGlow(target, nozzle.x, nozzle.y, 46, Color(170, 95, 35));
    float tail = 34 + rand() % 18;
    for (float scale : {1.f, 0.6f})
        drawPolygon(target, {place.transformPoint(-38, -6 * scale),
                             place.transformPoint(-40 - tail * scale, 0),
                             place.transformPoint(-38, 6 * scale)}, scale == 1 ? RED : GOLD);
}

// Pasek z papieru jak podpis w intro: czerwone pole z wynikiem, dalej stan kadluba
inline void drawHud(RenderTarget &target, const Font &font, int score, int hull, bool danger)
{
    drawPolygon(target, {{0, 0}, {640, 0}, {618, 56}, {0, 64}}, INK);
    drawPolygon(target, {{0, 0}, {630, 0}, {610, 50}, {0, 58}}, CREAM);
    drawPolygon(target, {{0, 0}, {262, 0}, {240, 55}, {0, 58}}, RED);
    drawStar(target, 30, 28, 17, GOLD);
    drawLabel(target, font, "СЧЁТ " + to_string(score), 28, 58, 9, CREAM);
    drawLabel(target, font, "КОРПУС", 22, 280, 12, INK);

    for (int i = 0; i < 10; i++)
    {
        RectangleShape cell(Vector2f(10, 24));
        cell.setPosition(394 + i * 14, 13);
        cell.setFillColor(hull > i * 10 ? (danger ? RED : INK) : SAND);
        target.draw(cell);
    }
    drawLabel(target, font, to_string(hull) + "%", 22, 542, 12, danger ? RED : INK);
}

// Pasek w prawym gornym rogu, lustrzany do drawHud
inline void drawCorner(RenderTarget &target, float width)
{
    drawPolygon(target, {{W - width - 10, 0}, {W, 0}, {W, 64}, {W - width + 12, 56}}, INK);
    drawPolygon(target, {{W - width, 0}, {W, 0}, {W, 58}, {W - width + 20, 50}}, CREAM);
}

inline void drawWave(RenderTarget &target, const Font &font, int wave, int waves)
{
    drawCorner(target, 230);
    drawLabel(target, font, "ВОЛНА " + to_string(wave) + "/" + to_string(waves), 26, W - 26, 9, INK, 1);
}

inline void drawBossHealth(RenderTarget &target, const Font &font, float part)
{
    drawCorner(target, 500);
    drawLabel(target, font, "ПРИШЕЛЬЦЫ", 22, W - 462, 12, RED);
    drawPolygon(target, {{W - 262, 12}, {W - 22, 12}, {W - 22, 40}, {W - 262, 40}}, INK);
    drawPolygon(target, {{W - 258, 16}, {W - 258 + 232 * part, 16}, {W - 258 + 232 * part, 36}, {W - 258, 36}}, RED);
    for (int i = 1; i < 3; i++) // granice aktow
        drawPolygon(target, {{W - 260 + 232 * i / 3.f, 16}, {W - 256 + 232 * i / 3.f, 16}, {W - 256 + 232 * i / 3.f, 36}, {W - 260 + 232 * i / 3.f, 36}}, CREAM);
}

// Pauza: przyciemniona plansza i dwa paski papieru; selected: 0 - dalej, 1 - do menu
inline void drawPause(RenderTarget &target, const Font &font, int selected)
{
    drawPolygon(target, {{-20, -20}, {W + 20, -20}, {W + 20, H + 20}, {-20, H + 20}}, Color(INK.r, INK.g, INK.b, 170));
    drawPolygon(target, {{-20, 214}, {W + 20, 184}, {W + 20, 356}, {-20, 386}}, INK);
    drawPolygon(target, {{-20, 220}, {W + 20, 190}, {W + 20, 350}, {-20, 380}}, RED);
    drawPolygon(target, {{-20, 368}, {W + 20, 338}, {W + 20, 350}, {-20, 380}}, GOLD);
    drawLabel(target, font, "ПАУЗА", 84, W / 2, 218, CREAM, 0.5);
    drawLabel(target, font, "PAUSE", 20, W / 2, 318, CREAM, 0.5);

    const char *const items[2][2] = {{"ПРОДОЛЖИТЬ", "Continue"}, {"В МЕНЮ", "Quit to menu"}};
    for (int i = 0; i < 2; i++)
    {
        const float y = 430 + i * 112, left = W / 2 - 220, right = W / 2 + 220;
        drawPolygon(target, {{left - 6, y - 6}, {right + 20, y - 12}, {right - 2, y + 86}, {left - 26, y + 92}}, INK);
        drawPolygon(target, {{left, y}, {right + 12, y - 6}, {right - 7, y + 80}, {left - 18, y + 86}}, i == selected ? GOLD : CREAM);
        if (i == selected)
            drawStar(target, left + 28, y + 40, 20, RED);
        drawLabel(target, font, items[i][0], 34, W / 2 + 14, y + 6, i == selected ? DARK_RED : INK, 0.5);
        drawLabel(target, font, items[i][1], 16, W / 2 + 14, y + 52, i == selected ? INK : DARK_RED, 0.5);
    }
}

// Dym z wraku. Klebow przybywa od chwili upadku
inline void drawSmoke(RenderTarget &target, const Poster &smoke, float x, float y, float t)
{
    const int puffs = 9;
    const float life = 5;
    for (int i = puffs - 1; i >= 0; i--)
    {
        float age = t - i * life / puffs;
        if (age < 0)
            continue;
        age = fmod(age, life) / life;
        float drift = sin(i * 2.4f) * 22 - age * age * 40;
        Sprite puff(smoke.texture);
        puff.setOrigin(smoke.width() / 2, smoke.height() / 2);
        puff.setPosition(x + drift, y - age * 520);
        float size = 0.16f + 0.75f * age;
        puff.setScale(size, size);
        puff.setRotation(i * 70 + age * 40);
        puff.setColor(Color(255, 255, 255, 255 * min(1.f, (1 - age) * 2.2f)));
        target.draw(puff);
    }
}

inline void drawFire(RenderTarget &target, float x, float y, float size, float t)
{
    float flicker = 0.85f + 0.3f * filmNoise(t, int(x));
    drawGlow(target, x, y - size * 0.4f, size * 2.6f * flicker, Color(150, 50, 15));
    const Color colors[] = {INK, RED, GOLD, CREAM};
    const float scales[] = {1.12f, 1, 0.66f, 0.3f};
    for (int layer = 0; layer < 4; layer++)
        for (int i = -1; i <= 1; i++) // trzy jezyki, srodkowy najwyzszy
        {
            float k = scales[layer], tall = size * (i ? 0.95f : 1.5f) * (0.8f + 0.4f * filmNoise(t, int(x) + i + 5)) * k;
            float px = x + i * size * 0.42f, lean = size * 0.35f * (filmNoise(t, int(x) + i + 9) - 0.3f);
            drawPolygon(target, {{px - size * 0.36f * k, y}, {px - size * 0.3f * k, y - tall * 0.35f}, {px + lean, y - tall},
                                 {px + size * 0.3f * k, y - tall * 0.4f}, {px + size * 0.36f * k, y}}, colors[layer]);
        }
}

// time: sekundy od konca gry. Najpierw widac wybuch, potem ciecie na plakat z wrakiem
const float GAME_OVER_CUT = 0.9f;

inline void drawGameOver(RenderTarget &target, const Font &font, const BoardArt &art, int score, int place, float time)
{
    const float t = time - GAME_OVER_CUT;
    if (t < 0)
        return;

    const float landing = 0.35f; // dziob wbija sie w ziemie
    float shake = t < landing ? 1 : 1 + 14 * max(0.f, 1 - (t - landing) / 0.6f);
    Camera camera(target, W / 2, H / 2, 1.03f, time, shake);

    const float ground = 672, wreckX = W * 0.62f;

    // Czarne niebo, a zamiast ksiezyca krzyczaca maska z tarczy Moora
    const float moonX = W * 0.77f, moonY = 285 + 420 * (1 - easeOut((t - 0.2f) / 2.2f));
    const float moon = 0.68f + 0.012f * min(t, 12.f);
    target.clear(INK);
    drawRays(target, moonX, moonY, 24, Color(92, 10, 14), t * 2);
    drawGlow(target, moonX, moonY, 430, Color(110, 22, 16));
    drawSmoke(target, art.smoke, wreckX + 40, ground - 160, t - landing); // za maska, zeby jej nie zaslaniac
    art.mask.drawMiddle(target, moonX, moonY, moon, 5 + sin(t * 0.7f) * 2);
    float stare = easeOut((t - 2) / 1.5f) * (0.7f + 0.3f * sin(t * 3)); // oczy zaczynaja sie zarzyc
    for (float side : {-1.f, 1.f})
        drawGlow(target, moonX + (3 + side * 53) * moon, moonY + (-84 + side * 4) * moon, 34 * moon, Color(235 * stare, 45 * stare, 15 * stare));

    float fall = 1 - min(1.f, t / landing);
    art.wreckTail.drawMiddle(target, wreckX - 185 - 260 * fall, ground - 62 - 420 * fall, 0.72f, -64 - 90 * fall);
    drawFire(target, wreckX - 60, ground + 8, 44 * min(1.f, max(0.f, t - landing) * 3), t);
    art.wreckNose.drawMiddle(target, wreckX + 95 - 330 * fall, ground - 62 - 560 * fall, 0.82f, 152);
    drawFire(target, wreckX + 42, ground - 142, 28 * min(1.f, max(0.f, t - landing) * 3), t + 3);
    art.wreckFin.drawMiddle(target, wreckX + 270 + 200 * fall, ground - 30 - 500 * fall, 0.62f, 28 + 200 * fall);

    // Ziemia pelna kosci, przed wrakiem
    float soil = (W + 60) / art.bones.width();
    drawPolygon(target, {{-40, ground + 60}, {W + 40, ground + 60}, {W + 40, H + 40}, {-40, H + 40}}, INK);
    art.bones.draw(target, -30, ground - 8, soil);

    // Napis uderza z lewej
    const float slide = -W * (1 - easeOut((t - 0.7f) / 0.25f)), x = W * 0.29f;
    drawPolygon(target, {{slide - 30, 96}, {slide + W * 0.575f, 70}, {slide + W * 0.545f, 262}, {slide - 30, 288}}, CREAM);
    drawPolygon(target, {{slide - 30, 298}, {slide + W * 0.543f, 272}, {slide + W * 0.541f, 284}, {slide - 30, 310}}, RED);
    const int big = min(80.f, W * 0.0535f);
    drawLabel(target, font, "КОНЕЦ ИГРЫ", big, slide + x, 165 - big * 0.62f, RED, 0.5);
    drawLabel(target, font, "GAME OVER", 24, slide + x, 224, INK, 0.5);
    if (t < 1.2f)
        return;

    drawLabel(target, font, "СЧЁТ: " + to_string(score), 56, x, 330, CREAM, 0.5);
    if (place == 1)
        drawLabel(target, font, "НОВЫЙ РЕКОРД!", 38, x, 415, GOLD, 0.5);
    else if (place > 1)
        drawLabel(target, font, "МЕСТО В ТАБЛИЦЕ: " + to_string(place), 30, x, 418, GOLD, 0.5);
    drawLabel(target, font, "ENTER - МЕНЮ", 22, x, 472, CREAM, 0.5);
}

// Plakat zwyciestwa; t - sekundy od pokazania
inline void drawVictory(RenderTarget &target, const Font &font, const BoardArt &art, int score, int place, float t)
{
    Camera camera(target, W / 2, H / 2, 1.03f, t, 1 + 10 * max(0.f, 1 - t / 0.5f));
    const float starX = W * 0.75f, starY = 330;
    target.clear(CREAM);
    drawRays(target, starX, starY, 24, GOLD, t * 6);
    float grow = easeOut(t / 0.5f) * (1 + 0.02f * sin(t * 3));
    drawStar(target, starX, starY, 352 * grow, INK);
    drawStar(target, starX, starY, 336 * grow, RED);

    float crew = min(0.78f, W * 0.00052f), rise = 500 * (1 - easeOut((t - 0.3f) / 0.6f));
    art.heroes.drawMiddle(target, W + 24 - art.heroes.width() * crew / 2, 640 - art.heroes.height() * crew / 2 + rise, crew);

    // Pochod wychodzi na ulice
    const float top = 606 + 260 * (1 - easeOut((t - 0.6f) / 0.6f)), scale = max(0.5f, (W + 80) / (art.march.width() - 100));
    drawPolygon(target, {{-40, top - 12}, {W + 40, top - 32}, {W + 40, H + 60}, {-40, H + 60}}, INK);
    drawPolygon(target, {{-40, top - 6}, {W + 40, top - 26}, {W + 40, H + 60}, {-40, H + 60}}, CREAM);
    VertexArray crowd(Quads);
    float shift = 20 + min(t * 14, art.march.width() - (W + 80) / scale - 40);
    for (Vector2f corner : {Vector2f(-40, top + 4), Vector2f(W + 40, top - 16), Vector2f(W + 40, H + 40), Vector2f(-40, H + 40)})
        crowd.append(Vertex(corner, Vector2f(shift + (corner.x + 40) / scale, 70 + (corner.y - top) / scale)));
    target.draw(crowd, &art.march.texture);

    const float slide = -W * (1 - easeOut((t - 0.5f) / 0.25f)), x = W * 0.27f;
    drawPolygon(target, {{slide - 30, 64}, {slide + W * 0.535f, 38}, {slide + W * 0.505f, 254}, {slide - 30, 280}}, INK);
    drawPolygon(target, {{slide - 30, 72}, {slide + W * 0.528f, 46}, {slide + W * 0.5f, 246}, {slide - 30, 272}}, RED);
    drawPolygon(target, {{slide - 30, 258}, {slide + W * 0.502f, 232}, {slide + W * 0.5f, 246}, {slide - 30, 272}}, GOLD);
    const int big = min(110.f, W * 0.075f);
    drawLabel(target, font, "ПОБЕДА!", big, slide + x, 146 - big * 0.62f, CREAM, 0.5);
    drawLabel(target, font, "VICTORY!", 24, slide + x, 205, CREAM, 0.5);
    if (t < 1)
        return;

    drawLabel(target, font, "ЗВЕЗДА 1953 ГОДА ДОГНАНА!", 26, x, 300, INK, 0.5);
    drawLabel(target, font, "The star of 1953 has been caught!", 16, x, 338, DARK_RED, 0.5);
    drawLabel(target, font, "СЧЁТ: " + to_string(score), 56, x, 378, RED, 0.5);
    if (place == 1)
        drawLabel(target, font, "НОВЫЙ РЕКОРД!", 36, x, 458, DARK_RED, 0.5);
    else if (place > 1)
        drawLabel(target, font, "МЕСТО В ТАБЛИЦЕ: " + to_string(place), 28, x, 462, DARK_RED, 0.5);
    drawLabel(target, font, "ENTER - МЕНЮ", 22, x, 520, INK, 0.5);
}
