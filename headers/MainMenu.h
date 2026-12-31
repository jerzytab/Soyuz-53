#pragma once

#include "Main.h"
#include "Soviet.h"

using namespace std;
using namespace sf;

const char *const MENU_ITEMS[MAX_NUMBER_OF_ITEMS][2] = {
    {"ИГРАТЬ", "PLAY"},
    {"РЕКОРДЫ", "LEADERBOARD"},
    {"НАСТРОЙКИ", "OPTIONS"},
    {"ВЫХОД", "EXIT"},
};

const float MENU_TOP = 240;
const float MENU_STEP = 100;

MainMenu::MainMenu(float width, float height)
{
    size = Vector2f(width, height);
    selectedItemIndex = 0;
    barY = MENU_TOP;
    font.loadFromFile(SOVIET_FONT);
    poster.loadFromFile("images/backgroundMainMenu.jpg");
    poster.setSmooth(true);
}

MainMenu::~MainMenu()
{
}

void MainMenu::draw(RenderTarget &window)
{
    const float edge = size.x - 380; // gorny koniec skosnej krawedzi plakatu

    // Czerwone tlo z promieniami, pelny obrot co 2 minuty
    window.clear(RED);
    drawRays(window, 250, 820, 20, Color(138, 16, 18, 110), clock.getElapsedTime().asSeconds() * 3);

    // Plakat po prawej, w swoich proporcjach i ze skosna krawedzia
    float scale = size.y / poster.getSize().y;
    float left = size.x - poster.getSize().x * scale;
    VertexArray picture(Quads);
    for (Vector2f corner : {Vector2f(edge, 0), Vector2f(size.x, 0), size, Vector2f(edge - 80, size.y)})
        picture.append(Vertex(corner, Vector2f((corner.x - left) / scale, corner.y / scale)));
    window.draw(picture, &poster);
    drawPolygon(window, {{edge, 0}, {edge + 10, 0}, {edge - 70, size.y}, {edge - 80, size.y}}, GOLD);
    drawPolygon(window, {{0, 0}, {edge, 0}, {edge - 17, 150}, {0, 190}}, DARK_RED);

    drawStar(window, 68, 92, 40, GOLD);
    drawLabel(window, font, "СОЮЗ-53", 82, 125, 38, CREAM);

    barY += (MENU_TOP + selectedItemIndex * MENU_STEP - barY) * 0.2f;
    drawPolygon(window, {{0, barY}, {470, barY}, {450, barY + 82}, {0, barY + 82}}, CREAM);
    drawStar(window, 45, barY + 42, 22, RED);

    for (int i = 0; i < MAX_NUMBER_OF_ITEMS; i++)
    {
        float y = MENU_TOP + i * MENU_STEP;
        bool selected = fabs(barY - y) < MENU_STEP / 2; // pasek jest pod ta pozycja
        drawLabel(window, font, MENU_ITEMS[i][0], 42, 85, y + 4, selected ? RED : CREAM);
        drawLabel(window, font, MENU_ITEMS[i][1], 16, 87, y + 55, selected ? DARK_RED : SAND);
    }
    drawLabel(window, font, "ВПЕРЁД, К ЗВЁЗДАМ!", 24, 50, 668, GOLD);
}

void MainMenu::MoveUp()
{
    if (selectedItemIndex > 0)
        selectedItemIndex--;
}

void MainMenu::MoveDown()
{
    if (selectedItemIndex + 1 < MAX_NUMBER_OF_ITEMS)
        selectedItemIndex++;
}
