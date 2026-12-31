#pragma once

// Wyglad rozgrywki: kolaz z tych samych plakatow co intro. Wycinki leza w images/game

#include "Commander.h"
#include "Poster.h"
#include "Shots.h"
#include <string>
#include <vector>

using namespace std;
using namespace sf;

enum Place { MOON, ORBIT, SHIP }; // gdzie toczy sie misja

struct BoardArt
{
    Poster cosmos{"game/cosmos.jpg"}, earth{"game/earth.png"}, sputnik{"game/sputnik.png"};
    CommanderArt commanders;
    ShotArt shots;
    Poster ship{"game/ship.png"};
    Poster rocks[3] = {{"game/rock1.png"}, {"game/rock2.png"}, {"game/rock3.png"}};
    Poster crew{"intro/crew.png"}, pilots{"intro/pilots.png"};
    Poster mask{"game/mask.png"}, bones{"game/bones.png"}, smoke{"game/smoke.png"}; // koniec gry
    Poster wreckNose{"game/wreck_nose.png"}, wreckTail{"game/wreck_tail.png"}, wreckFin{"game/wreck_fin.png"};
    Poster saucer{"game/saucer.png"}, beam{"intro/beam.jpg", true}, bolt{"game/bolt.png"};
    Poster minions[9] = {{"game/scout.png"}, {"game/hunter.png"}, {"game/mine.png"}, // kolejnosc jak w MinionKind
                         {"game/knight.png"}, {"game/head.png"}, {"game/bunker.png"},
                         {"game/motor.png"}, {"game/core.png"}, {"game/eye.png"}};
    Poster moon{"game/moon.png"}, king{"game/king.png"}, star{"game/star.png"}; // Ksiezyc
    Poster wall{"game/wall.png", true}, wheel{"game/wheel.png"}, core{"game/core.png"}, motor{"game/motor.png"}; // wnetrze statku
    Poster scrap[3] = {{"game/wheel.png"}, {"game/scrap1.png"}, {"game/scrap2.png"}}; // zlom zamiast asteroid
    Poster kingFire{"bosses/king_fire.png"}, kingNight{"bosses/king_night.png"}, halo{"bosses/halo.png"}; // bossowie w dalszych aktach
    Poster saucerRam{"bosses/saucer_ram.png"}, saucerBurnt{"bosses/saucer_burnt.png"};
    Poster spikes{"bosses/spikes.png"}, coreHot{"bosses/core_hot.png"}, motorHot{"bosses/motor_hot.png"};
    Poster corona{"bosses/corona.png"}, starFace{"bosses/star_face.png"}, comet{"bosses/comet.png"};
    Poster hero{"menu/cosmonaut.png"}, bomber{"intro/bomber.png"}, march{"intro/march.jpg"}; // zwyciestwo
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

// Ksiezyc: Ziemia wschodzi zza gor, a grunt zaczyna sie nad GROUND
inline void drawMoon(RenderTarget &target, const BoardArt &art, float margin, float t)
{
    float scale = max((W + 2 * margin) / art.cosmos.width(), (H + 2 * margin) / art.cosmos.height());
    art.cosmos.draw(target, -margin, -margin, scale, Color(150, 150, 175));
    art.earth.draw(target, W * 0.6f, 455 - 40 * easeOut(t / 40), 0.42f, Color(215, 220, 230));
    float ground = max(1.f, (W + 2 * margin) / art.moon.width());
    art.moon.draw(target, -margin, 690 - 105 * ground, ground, Color(205, 205, 222));
}

// Wnetrze statku obcych: czerwona sciana z oknami przesuwa sie, bo statek leci w glab. way: przebyta droga
inline void drawShip(RenderTarget &target, const BoardArt &art, float margin, float way)
{
    float scale = max((W + 2 * margin) / art.cosmos.width(), (H + 2 * margin) / art.cosmos.height());
    art.cosmos.draw(target, -margin, -margin, scale, Color(190, 190, 210));
    const float size = art.wall.width(), stretch = (H + 2 * margin) / art.wall.height();
    const float shift = fmod(way, size);
    Sprite wall(art.wall.texture, IntRect(0, 0, W + 2 * margin + size + 2, art.wall.height()));
    wall.setPosition(-margin - shift, -margin);
    wall.setScale(1, stretch);
    wall.setColor(Color(205, 195, 195));
    target.draw(wall);
    for (float x = -margin - shift; x < W + margin + 100; x += size / 2) // kola zaworow na wregach
    {
        Sprite wheel(art.wheel.texture);
        wheel.setOrigin(art.wheel.width() / 2, art.wheel.height() / 2);
        wheel.setPosition(x, 583);
        wheel.setScale(0.52f, 0.52f);
        wheel.setRotation(way * 0.35f);
        wheel.setColor(Color(150, 140, 140));
        target.draw(wheel);
    }
}

inline void drawPlace(RenderTarget &target, const BoardArt &art, Place place, float margin, float t, float way)
{
    if (place == MOON)
        drawMoon(target, art, margin, t);
    else if (place == ORBIT)
        drawCosmos(target, art, margin, t);
    else
        drawShip(target, art, margin, way);
}

const float MOTOR_SCALE = 0.42f, CORE_SCALE = 0.38f;

// Silnik gwiazdy, dziobem w strone direction (stopnie)
inline void drawMotor(RenderTarget &target, const Poster &motor, float x, float y, float direction, float scale, Color color = Color::White)
{
    Sprite engine(motor.texture);
    engine.setOrigin(motor.width() / 2, motor.height() / 2);
    engine.setPosition(x, y);
    engine.setScale(scale * MOTOR_SCALE, scale * MOTOR_SCALE);
    engine.setRotation(direction + 180); // na plakacie dziob jest z lewej
    engine.setColor(color);
    target.draw(engine);
}

// Serce statku: silniki jak ramiona gwiazdy, a w srodku wirujaca tarcza. reach: odleglosc silnikow od srodka
inline void drawHeart(RenderTarget &target, const Poster &core, const Poster &motor, float x, float y, float spin, float reach,
                      int motors, float scale, Color color = Color::White)
{
    for (int i = 0; i < motors; i++)
    {
        const float direction = spin + i * 360.f / motors;
        drawMotor(target, motor, x + cos(direction * DEGTORAD) * reach * scale, y + sin(direction * DEGTORAD) * reach * scale,
                  direction, scale, color);
    }
    Sprite disc(core.texture);
    disc.setOrigin(core.width() / 2, core.height() / 2);
    disc.setPosition(x, y);
    disc.setScale(scale * CORE_SCALE, scale * CORE_SCALE);
    disc.setRotation(-spin * 3);
    disc.setColor(color);
    target.draw(disc);
}

// Plomien z dyszy rakiety; angle jak w Entity
inline void drawFlame(RenderTarget &target, float x, float y, float angle, float size = 1)
{
    Transform place;
    place.translate(x, y).rotate(angle).scale(size, size);
    Vector2f nozzle = place.transformPoint(-42, 0);
    drawGlow(target, nozzle.x, nozzle.y, 46 * size, Color(170, 95, 35));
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

// Ladunek «Катюши» pod stanem kadluba; charge 0-1
inline void drawCharge(RenderTarget &target, const Font &font, const CommanderArt &art, int commander, float charge, bool active, float t)
{
    const float x = 92;
    const bool ready = charge >= 1 && !active;
    const bool blink = active || (ready && fmod(t, 0.6f) < 0.3f);
    drawPolygon(target, {{x, 70}, {x + 346, 68}, {x + 330, 110}, {x, 114}}, INK);
    drawPolygon(target, {{x, 70}, {x + 336, 68}, {x + 322, 104}, {x, 108}}, blink ? GOLD : CREAM);
    drawLabel(target, font, string("«") + COMMANDERS[commander].attackName + "»", 18, x + 18, 77, ready || active ? DARK_RED : INK);
    if (ready)
        drawLabel(target, font, "E - ОГОНЬ!", 18, x + 160, 77, DARK_RED);
    else
        for (int i = 0; i < 10; i++)
            drawStar(target, x + 166 + i * 16, 89, 9, charge * 10 >= i + (active ? 0.01f : 1) ? RED : Color(170, 152, 112));
    art.drawFace(target, commander, 10, 74, 78);
}

// Luk wokol statku pokazuje, ile brakuje do nastepnego uniku; part 0-1
inline void drawDashRing(RenderTarget &target, float x, float y, float part)
{
    VertexArray arc(TriangleStrip);
    const int steps = 40 * part;
    for (int i = 0; i <= steps; i++)
    {
        float a = (i / 40.f - 0.25f) * 6.2831853f;
        for (float r : {52.f, 57.f})
            arc.append(Vertex(Vector2f(x + cos(a) * r, y + sin(a) * r), Color(GOLD.r, GOLD.g, GOLD.b, 170)));
    }
    target.draw(arc);
}

// Haslo przed salwa: wstega przecina plansze, gdy gra stoi; t 0-1
inline void drawSuperTitle(RenderTarget &target, const Font &font, const string &name, float t)
{
    const float slide = (1 - easeOut(t / 0.3f)) * (W + 100), y = 400;
    drawPolygon(target, {{-20, -20}, {W + 20, -20}, {W + 20, H + 20}, {-20, H + 20}}, Color(INK.r, INK.g, INK.b, 120));
    drawPolygon(target, {{-40 - slide, y - 62}, {W + 40 - slide, y - 112}, {W + 40 - slide, y + 72}, {-40 - slide, y + 122}}, INK);
    drawPolygon(target, {{-40 - slide, y - 54}, {W + 40 - slide, y - 104}, {W + 40 - slide, y + 64}, {-40 - slide, y + 114}}, RED);
    for (float edge : {-48.f, 94.f})
        drawPolygon(target, {{-40 - slide, y + edge}, {W + 40 - slide, y + edge - 50}, {W + 40 - slide, y + edge - 36}, {-40 - slide, y + edge + 14}}, GOLD);
    const float drift = slide + t * 40;
    drawLabel(target, font, name + "!", 96, W / 2 + drift + 5, y - 56, INK, 0.5);
    drawLabel(target, font, name + "!", 96, W / 2 + drift, y - 61, CREAM, 0.5);
    for (int side : {-1, 1})
        for (int i = 0; i < 2; i++)
            drawStar(target, W / 2 + drift + side * (360 + i * 100), y + 5 - side * 8, 34 - i * 8, GOLD);
}

// Plansza przed misja: cel czai sie w cieniu, a haslo wbija sie na wstedze
inline void drawMissionCard(RenderTarget &target, const Font &font, const BoardArt &art, int number, Place where,
                            const string &place, const string &russian, const string &english, float t)
{
    Camera camera(target, W / 2, H / 2, 1.06f + t * 0.012f, t, t < 0.3f ? 7 : 1.2f);
    drawPlace(target, art, where, 30, t, t * 60);
    const Color shadow(8, 8, 16);
    if (where == MOON)
        art.king.draw(target, W * 0.74f - t * 9, 372, 0.52f, shadow);
    else if (where == ORBIT)
        art.saucer.draw(target, W * 0.62f - t * 12, 105, 0.6f, shadow);
    else
        drawHeart(target, art.core, art.motor, W * 0.8f - t * 9, 400, t * 9, 140, 5, 1.1f, shadow);

    const float slide = -(W + 100) * (1 - easeOut(t / 0.18f)), edge = W * 0.6f;
    drawPolygon(target, {{slide - 60, 196}, {slide + edge + 10, 150}, {slide + edge - 34, 440}, {slide - 60, 474}}, INK);
    drawPolygon(target, {{slide - 60, 204}, {slide + edge, 159}, {slide + edge - 41, 431}, {slide - 60, 465}}, RED);
    drawPolygon(target, {{slide - 60, 446}, {slide + edge - 38, 413}, {slide + edge - 41, 431}, {slide - 60, 465}}, GOLD);
    drawLabel(target, font, "МИССИЯ " + to_string(number), 38, slide + 100, 206, GOLD);
    if (t > 0.35f)
    {
        const int size = min(128.f, W * 0.083f); // na waskiej planszy wstega jest krotsza
        const float top = 252 + (128 - size) * 0.6f;
        drawLabel(target, font, place, size, 94 + 6, top + 6, INK);
        drawLabel(target, font, place, size, 94, top, CREAM);
    }
    if (t > 0.8f)
    {
        const float rows = -(W + 100) * (1 - easeOut((t - 0.8f) / 0.2f));
        drawPolygon(target, {{rows - 60, 494}, {rows + edge + 40, 466}, {rows + edge + 20, 590}, {rows - 60, 612}}, INK);
        drawPolygon(target, {{rows - 60, 501}, {rows + edge + 32, 474}, {rows + edge + 14, 583}, {rows - 60, 604}}, CREAM);
        drawText(target, font, utf8(russian).substring(0, (t - 0.9f) * 34 > 0 ? (t - 0.9f) * 34 : 0), 25, rows + 100, 508, INK);
        drawLabel(target, font, english, 18, rows + 101, 551, DARK_RED);
    }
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

inline void drawBossHealth(RenderTarget &target, const Font &font, const string &name, float part, int acts)
{
    const bool tight = utf8(name).getSize() > 11; // dluga nazwa weszlaby na pasek
    drawCorner(target, 500);
    drawLabel(target, font, name, tight ? 19 : 22, W - 462, tight ? 14 : 12, RED);
    drawPolygon(target, {{W - 262, 12}, {W - 22, 12}, {W - 22, 40}, {W - 262, 40}}, INK);
    drawPolygon(target, {{W - 258, 16}, {W - 258 + 232 * part, 16}, {W - 258 + 232 * part, 36}, {W - 258, 36}}, RED);
    for (int i = 1; i < acts; i++) // granice aktow
    {
        const float border = W - 258 + 232.f * i / acts;
        drawPolygon(target, {{border - 2, 16}, {border + 2, 16}, {border + 2, 36}, {border - 2, 36}}, CREAM);
    }
}

// Pozycja do wyboru: pasek papieru ze srodkiem w x, wybrany jest zloty z gwiazda
inline void drawChoice(RenderTarget &target, const Font &font, const string &russian, const string &english,
                       float x, float y, float half, bool selected)
{
    const float left = x - half, right = x + half;
    drawPolygon(target, {{left - 6, y - 6}, {right + 20, y - 12}, {right - 2, y + 86}, {left - 26, y + 92}}, INK);
    drawPolygon(target, {{left, y}, {right + 12, y - 6}, {right - 7, y + 80}, {left - 18, y + 86}}, selected ? GOLD : CREAM);
    if (selected)
        drawStar(target, left + 28, y + 40, 20, RED);
    drawLabel(target, font, russian, 34, x + 14, y + 6, selected ? DARK_RED : INK, 0.5);
    drawLabel(target, font, english, 16, x + 14, y + 52, selected ? INK : DARK_RED, 0.5);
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
        drawChoice(target, font, items[i][0], items[i][1], W / 2, 430 + i * 112, 220, i == selected);
    drawLabel(target, font, "W A D - ПОЛЁТ     МЫШЬ - ОГОНЬ     ПРОБЕЛ - УКЛОНЕНИЕ     E - «КАТЮША»", 20, W / 2, 690, CREAM, 0.5);
    drawLabel(target, font, "Fly     Shoot     Space: dodge (with A / D: sideways)     E: Katyusha salvo", 15, W / 2, 724, SAND, 0.5);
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
const float GAME_OVER_CHOICE = GAME_OVER_CUT + 1.2f; // od tej chwili mozna wybrac: 0 - powtorka, 1 - do menu

inline void drawGameOver(RenderTarget &target, const Font &font, const BoardArt &art, int score, int place, int selected, float time)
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
    if (time < GAME_OVER_CHOICE)
        return;

    drawLabel(target, font, "СЧЁТ: " + to_string(score), 56, x, 330, CREAM, 0.5);
    if (place == 1)
        drawLabel(target, font, "НОВЫЙ РЕКОРД!", 38, x, 415, GOLD, 0.5);
    else if (place > 1)
        drawLabel(target, font, "МЕСТО В ТАБЛИЦЕ: " + to_string(place), 30, x, 418, GOLD, 0.5);

    const char *const items[2][2] = {{"ЕЩЁ РАЗ!", "Try the mission again"}, {"В МЕНЮ", "Quit to menu"}};
    for (int i = 0; i < 2; i++)
        drawChoice(target, font, items[i][0], items[i][1], x, 486 + i * 104, 190, i == selected);
}

// Tarcza: obrecz z krecacymi sie gwiazdami; pod koniec mruga
inline void drawShield(RenderTarget &target, float x, float y, float r, float left, float t)
{
    if (left < 1 && fmod(left, 0.2f) < 0.1f)
        return;
    drawGlow(target, x, y, r * 1.25f, Color(70, 100, 120));
    CircleShape ring(r, 60);
    ring.setOrigin(r, r);
    ring.setPosition(x, y);
    ring.setFillColor(Color(CREAM.r, CREAM.g, CREAM.b, 36));
    ring.setOutlineColor(CREAM);
    ring.setOutlineThickness(4);
    target.draw(ring);
    for (int i = 0; i < 5; i++)
    {
        const float a = t * 2.2f + i * 6.2831853f / 5;
        drawStar(target, x + cos(a) * r, y + sin(a) * r, 13, INK);
        drawStar(target, x + cos(a) * r, y + sin(a) * r, 10, RED);
    }
}
