#pragma once

// Dowodcy do wyboru: kazdy ma wlasny strzal, cechy statku, superatak i portret z plakatu

#include "Poster.h"
#include <string>

using namespace std;
using namespace sf;

enum SuperAttack
{
    KATYUSHA,  // salwa rakiet, ktore same szukaja celow
    AFTERBURN, // wszystko poza statkiem zwalnia
    SHIELD,    // tarcza odsyla pociski do bossa
    SPUTNIKS   // dwa satelity kraza wokol statku i strzelaja
};

struct Shot
{
    float delay;  // sekundy miedzy strzalami
    float power;  // 1 to jedno zwykle trafienie
    int count;    // pociski w wachlarzu
    float spread; // stopnie miedzy nimi
    int range;    // klatki lotu; 0 - az do brzegu planszy
    int pierces;  // ile wrogow pocisk przebija, zanim zniknie
    float size, radius;
};

struct Commander
{
    const char *name, *english;
    const char *shot[2], *trait[2], *superText[2]; // opis po rosyjsku i angielsku
    int stars[3];                                  // sila, szybkosc, pancerz: 1-5
    Color color;
    int edge;     // brzeg plakatu, zza ktorego wyglada: -1 lewy, 1 prawy, 0 stoi na srodku
    IntRect face; // cala glowa na portrecie, do malych zdjec

    Shot weapon;
    float dashDelay; // sekundy miedzy unikami
    bool rams;       // unik rani wrogow
    float harm;      // mnoznik obrazen, jakie dostaje statek
    float thrust, maxSpeed;

    SuperAttack attack;
    const char *attackName;
    const char *ready[2]; // komunikat, gdy superatak sie naladuje
    float attackSeconds;
};

const int COMMANDER_COUNT = 4;
const Commander COMMANDERS[COMMANDER_COUNT] = {
    {"СОКОЛ", "Falcon",
     {"Меткий одиночный выстрел", "A single accurate shot"},
     {"Надёжный корабль без слабых мест", "A reliable ship with no weak spots"},
     {"12 ракет сами находят цель", "12 homing rockets"},
     {3, 3, 3}, Color(196, 30, 24), 1, IntRect(75, -8, 252, 252),
     {0.15f, 1, 1, 0, 0, 0, 24, 1}, 1.2f, false, 1, 0.2f, 15,
     KATYUSHA, "КАТЮША", {"«КАТЮША» ГОТОВА!", "Katyusha is ready! Press E"}, 0},
    {"МОЛНИЯ", "Lightning",
     {"Быстрая очередь слабых пуль", "Rapid fire, weak bullets"},
     {"Таранит врагов уклонением, но корпус тонкий", "Dodges often and rams enemies, but the hull is thin"},
     {"Всё вокруг замедляется на 4 секунды", "Everything else slows down for 4 seconds"},
     {2, 5, 1}, Color(232, 160, 36), 1, IntRect(104, -4, 274, 274),
     {0.09f, 0.55f, 1, 0, 0, 0, 17, 1}, 0.6f, true, 1.25f, 0.24f, 17,
     AFTERBURN, "ФОРСАЖ", {"«ФОРСАЖ» ГОТОВ!", "Afterburner is ready! Press E"}, 4},
    {"БРОНЯ", "Armour",
     {"Тяжёлый снаряд пробивает врагов насквозь", "A slow heavy shell that goes through enemies"},
     {"Толстая броня, но корабль медленный", "Takes less damage, but the ship is slow"},
     {"Щит возвращает пули врагу 5 секунд", "A shield sends bullets back for 5 seconds"},
     {4, 1, 5}, Color(58, 78, 92), 0, IntRect(22, -8, 298, 298),
     {0.42f, 3, 1, 0, 0, 2, 44, 8}, 1.2f, false, 2 / 3.f, 0.13f, 10,
     SHIELD, "ЩИТ", {"«ЩИТ» ГОТОВ!", "The shield is ready! Press E"}, 5},
    {"ИСКРА", "Spark",
     {"Три пули веером, но только вблизи", "Three bullets in a fan, short range"},
     {"Разгоняет толпу, но к боссу надо подлететь", "Clears crowds, but must get close to a boss"},
     {"Два спутника стреляют 8 секунд", "Two satellites fire for 8 seconds"},
     {5, 3, 4}, Color(38, 104, 108), -1, IntRect(0, -4, 420, 420),
     {0.22f, 0.7f, 3, 8, 90, 0, 20, 1}, 1.f, false, 0.8f, 0.2f, 15,
     SPUTNIKS, "СПУТНИК", {"«СПУТНИК» ГОТОВ!", "The satellites are ready! Press E"}, 8},
};

struct CommanderArt
{
    Poster portraits[COMMANDER_COUNT] = {{"heroes/sokol.png"}, {"heroes/molniya.png"}, {"heroes/bronya.png"}, {"heroes/iskra.png"}};

    // Kwadratowe zdjecie samej twarzy w ramce
    void drawFace(RenderTarget &target, int number, float x, float y, float size) const
    {
        const Commander &who = COMMANDERS[number];
        const float edge = size * 0.045f;
        for (float grow : {2 * edge, edge, 0.f})
            drawPolygon(target, {{x - grow, y - grow}, {x + size + grow, y - grow}, {x + size + grow, y + size + grow}, {x - grow, y + size + grow}},
                        grow > edge ? INK : grow > 0 ? CREAM : who.color);
        // Kadr moze wystawac poza portret, a rozciagniety brzeg tekstury dalby smugi
        const Vector2u whole = portraits[number].texture.getSize();
        IntRect shown;
        who.face.intersects(IntRect(0, 0, whole.x, whole.y), shown);
        const float scale = size / who.face.width;
        Sprite face(portraits[number].texture, shown);
        face.setPosition(x + (shown.left - who.face.left) * scale, y + (shown.top - who.face.top) * scale);
        face.setScale(scale, scale);
        target.draw(face);
    }
};
