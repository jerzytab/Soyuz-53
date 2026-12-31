#pragma once

// Menu i ekrany poza gra: kolaz z tych samych plakatow co intro i rozgrywka

#include "Poster.h"
#include <string>

using namespace std;
using namespace sf;

#define MAX_NUMBER_OF_ITEMS 4

const char *const MENU_ITEMS[MAX_NUMBER_OF_ITEMS][2] = {
    {"ИГРАТЬ", "PLAY"},
    {"РЕКОРДЫ", "LEADERBOARD"},
    {"НАСТРОЙКИ", "OPTIONS"},
    {"ВЫХОД", "EXIT"},
};

const float MENU_TOP = 236;
const float MENU_STEP = 102;

struct MenuArt
{
    Poster cosmos{"game/cosmos.jpg"}, earth{"game/earth.png"}, sputnik{"game/sputnik.png"}, smoke{"game/smoke.png"};
    Poster rocket{"menu/rocket.png"}, pilots{"menu/pilots.png"}, cosmonaut{"menu/cosmonaut.png"};
};

// Okno w kosmos: okragly wycinek nieba w papierowej ramce
inline void drawPorthole(RenderTarget &target, const Poster &cosmos, float x, float y, float r, float t)
{
    CircleShape circle(r, 120);
    circle.setOrigin(r, r);
    circle.setPosition(x, y);
    circle.setTexture(&cosmos.texture);
    int side = 860, drift = 380 + 300 * sin(t / 25); // niebo powoli plynie
    circle.setTextureRect(IntRect(drift, 40, side, side));
    circle.setOutlineThickness(r * 0.035f);
    circle.setOutlineColor(CREAM);
    CircleShape ink(r * 1.055f, 120);
    ink.setOrigin(r * 1.055f, r * 1.055f);
    ink.setPosition(x, y);
    ink.setFillColor(INK);
    target.draw(ink);
    target.draw(circle);
}

// Pasek papieru wystajacy z lewej krawedzi, jak podpis w intro
inline void drawStrip(RenderTarget &target, float y, float length, float height, float slope, Color color)
{
    auto layer = [&](float grow, Color c)
    {
        drawPolygon(target, {{-20, y - grow}, {length + 14 + grow, y - slope - grow},
                             {length - 6 + grow, y - slope + height + grow}, {-20, y + height + grow}}, c);
    };
    layer(5, INK);
    layer(0, color);
}

class MainMenu
{
public:
    MainMenu(float width, float height) : size(width, height)
    {
        font.loadFromFile(SOVIET_FONT);
    }

    void draw(RenderTarget &window);

    // true, gdy wybor sie zmienil
    bool MoveUp() { return select(selectedItemIndex - 1); }
    bool MoveDown() { return select(selectedItemIndex + 1); }

    int GetPressedItem() { return selectedItemIndex; }

private:
    bool select(int item)
    {
        if (item < 0 || item >= MAX_NUMBER_OF_ITEMS)
            return false;
        selectedItemIndex = item;
        return true;
    }

    int selectedItemIndex = 0;
    float pulled[MAX_NUMBER_OF_ITEMS] = {}; // 0-1: jak daleko wysuniety jest pasek
    Font font;
    MenuArt art;
    Film film;
    Vector2f size;
    Clock clock;
};

inline void MainMenu::draw(RenderTarget &window)
{
    const float t = clock.getElapsedTime().asSeconds();
    // Kolaz po prawej zmniejsza sie na wezszych ekranach
    const float k = min(1.f, (size.x - 330) / 950);
    const float x = size.x - 325 * k, y = 345 - 60 * (1 - k);

    window.clear(RED);
    drawRays(window, x, y, 24, DARK_RED, t * 3);
    drawPorthole(window, art.cosmos, x, y, 292 * k, t);
    float way = fmod(t / 40 + 0.3f, 1.f) * 2 - 1; // sputnik przelatuje przez kolo
    if (fabs(way) < 0.62f)
    {
        Color dim(170, 185, 205, 255 * min(1.f, (0.62f - fabs(way)) * 8));
        art.sputnik.draw(window, x + (way * 260 - 60) * k, y - (way * 190 + 150) * k, 0.5f * k, dim);
    }

    // Ziemia z papierowa obwodka
    const float earth = 0.8f * k, earthX = size.x - 285 * k, earthY = size.y + 38 * k;
    for (float grow : {11.f, 6.f})
    {
        CircleShape edge(366 * earth + grow * k, 120);
        edge.setOrigin(edge.getRadius(), edge.getRadius());
        edge.setPosition(earthX, earthY);
        edge.setFillColor(grow > 6 ? INK : CREAM);
        window.draw(edge);
    }
    art.earth.draw(window, earthX - 380 * earth, earthY - 382 * earth, earth);

    // Rakieta unosi sie nad kolem, za nia smuga dymu
    const float tilt = 24, hover = sin(t * 1.3f) * 7 * k;
    Transform ship;
    ship.translate(x + 38 * k + hover * 0.4f, y - 62 * k - hover).rotate(tilt).scale(k, k);
    const Vector2f nozzle = ship.transformPoint(0, 268), back = ship.transformPoint(0, 269) - nozzle;
    const int puffs = 11;
    for (int i = puffs - 1; i >= 0; i--)
    {
        float age = fmod(t / 2.6f + float(i) / puffs, 1.f);
        Sprite puff(art.smoke.texture);
        puff.setOrigin(art.smoke.width() / 2, art.smoke.height() / 2);
        puff.setPosition(nozzle + back * (30 + age * 330) + Vector2f(sin(i * 2.4f) * 26 * age * k, 0));
        float scale = (0.14f + 0.42f * age) * k;
        puff.setScale(scale, scale);
        puff.setRotation(i * 70 + age * 60);
        puff.setColor(Color(255, 244, 222, 255 * min(1.f, (1 - age) * 2.5f)));
        window.draw(puff);
    }
    drawGlow(window, nozzle.x, nozzle.y, 130 * k, Color(180, 95, 30));
    float flame = 95 + 35 * filmNoise(t * 2, 3);
    for (float part : {1.f, 0.62f})
        drawPolygon(window, {ship.transformPoint(-19 * part, 258), ship.transformPoint(19 * part, 258),
                             ship.transformPoint(0, 262 + flame * part)}, part == 1 ? RED : GOLD);
    Sprite rocket(art.rocket.texture);
    rocket.setOrigin(art.rocket.width() / 2, art.rocket.height() / 2);
    rocket.setScale(0.7f, 0.7f);
    window.draw(rocket, ship);

    const float crew = 0.52f * k;
    art.pilots.draw(window, size.x - 880 * k + sin(t * 0.5f) * 3, size.y + 8 - art.pilots.height() * crew, crew);

    // Tytul jak czerwone plansze w intro
    drawPolygon(window, {{-20, 38}, {637, 4}, {606, 176}, {-20, 196}}, INK);
    drawPolygon(window, {{-20, 44}, {630, 10}, {601, 170}, {-20, 190}}, CREAM);
    drawPolygon(window, {{-20, 176}, {603, 157}, {601, 170}, {-20, 190}}, RED);
    drawStar(window, 66, 108, 40, RED);
    drawLabel(window, font, "СОЮЗ-53", 86, 122, 48, RED);

    for (int i = 0; i < MAX_NUMBER_OF_ITEMS; i++)
    {
        bool selected = i == selectedItemIndex;
        pulled[i] += ((selected ? 1 : 0) - pulled[i]) * 0.2f;
        float top = MENU_TOP + i * MENU_STEP, shift = pulled[i] * 42;
        drawStrip(window, top, 338 + pulled[i] * 78, 80, i % 2 ? 2 : 9, selected ? GOLD : CREAM);
        if (selected)
            drawStar(window, 46, top + 38, 22 * pulled[i], RED);
        drawLabel(window, font, MENU_ITEMS[i][0], 40, 45 + shift, top + 2, selected ? DARK_RED : INK);
        drawLabel(window, font, MENU_ITEMS[i][1], 15, 47 + shift, top + 51, selected ? INK : DARK_RED);
    }
    drawLabel(window, font, "ВПЕРЁД, К ЗВЁЗДАМ!", 22, 45, 664, GOLD);
    film.drawPrint(window);
}

// Szerokosc arkusza na ekranach rekordow i opcji
inline float sheetWidth(const RenderTarget &target)
{
    return target.getView().getSize().x - 400;
}

// Tlo rekordow i opcji: kartka papieru na czerwonym tle, obok kosmonauta. t - sekundy od wejscia
inline void drawScreen(RenderTarget &target, const Font &font, const MenuArt &art, const string &title, const string &subtitle, float t)
{
    const float w = target.getView().getSize().x, h = target.getView().getSize().y;
    const float sheet = sheetWidth(target), x = w - 205;

    target.clear(RED);
    drawRays(target, x, 300, 24, DARK_RED, t * 3);
    drawPorthole(target, art.cosmos, x + 20, 300, 235, t);

    drawPolygon(target, {{-20, 126}, {sheet + 6, 112}, {sheet - 8, h + 20}, {-20, h + 20}}, INK);
    drawPolygon(target, {{-20, 126}, {sheet, 112}, {sheet - 14, h + 20}, {-20, h + 20}}, CREAM);

    float rise = 60 * (1 - easeOut(t / 0.4f));
    art.cosmonaut.draw(target, w - 415, 62 + rise, 0.62f);

    drawPolygon(target, {{-20, -20}, {sheet + 50, -20}, {sheet + 24, 112}, {-20, 132}}, INK);
    drawPolygon(target, {{-20, -20}, {sheet + 43, -20}, {sheet + 18, 106}, {-20, 126}}, RED);
    drawPolygon(target, {{-20, 114}, {sheet + 20, 94}, {sheet + 18, 106}, {-20, 126}}, GOLD);
    drawStar(target, 58, 66, 32, GOLD);
    drawLabel(target, font, title, 52, 106, 30, CREAM);
    if (sheet > 700) // na waskim ekranie obok tytulu nie ma miejsca
        drawLabel(target, font, subtitle, 20, sheet - 10, 50, CREAM, 1);
    else
        drawLabel(target, font, subtitle, 18, sheet - 50, 682, DARK_RED, 1);
    drawLabel(target, font, "ESC - НАЗАД", 18, 50, 682, DARK_RED);
}

// Czerwona pieczatka, lekko przekrzywiona
inline void drawStamp(RenderTarget &target, const Font &font, const string &text, float x, float y, float t)
{
    const View normal = target.getView();
    View view = normal; // obrot i uderzenie pieczatki przez widok
    float slam = 1 + 1.5f * (1 - easeOut((t - 0.25f) / 0.15f));
    if (t < 0.25f)
        return;
    view.setCenter(x + (normal.getCenter().x - x) / slam, y + (normal.getCenter().y - y) / slam);
    view.setSize(normal.getSize() / slam);
    target.setView(view);

    RectangleShape frame(Vector2f(430, 110));
    frame.setOrigin(215, 55);
    frame.setPosition(x, y);
    frame.setRotation(-8);
    frame.setFillColor(Color::Transparent);
    frame.setOutlineColor(RED);
    frame.setOutlineThickness(7);
    target.draw(frame);
    Text label(utf8(text), font, 46);
    label.setStyle(Text::Bold);
    label.setFillColor(RED);
    FloatRect box = label.getLocalBounds();
    label.setOrigin(box.left + box.width / 2, box.top + box.height / 2);
    label.setPosition(x, y);
    label.setRotation(-8);
    target.draw(label);
    target.setView(normal);
}
