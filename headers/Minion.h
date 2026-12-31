#pragma once

// Mini przeciwnicy i pociski obcych. Czas liczony w klatkach (60/s)

#include "Main.h"
#include "Asteroid.h"
#include <math.h>
#include <stdlib.h>

using namespace std;
using namespace sf;

enum MinionKind { SCOUT, HUNTER, MINE, KNIGHT, HEAD, BUNKER, MOTOR, PROPELLER, EYE };
const int MINION_KINDS = 9;

struct MinionType
{
    float size, radius; // dluzszy bok obrazka i promien kolizji
    int health, points;
};
const MinionType MINION_TYPES[MINION_KINDS] = {
    {104, 30, 2, 30}, // zwiadowca: leci falujac i strzela
    {92, 28, 2, 40},  // lowca: maska, ktora goni gracza
    {66, 22, 1, 20},  // mina: wybucha odlamkami, gdy gracz jest blisko
    // Tylko na Ksiezycu:
    {128, 34, 3, 40}, // rycerz: skacze w strone gracza
    {82, 32, 2, 30},  // glowa cara: krazy wysoko i zrzuca pociski
    {112, 36, 4, 50}, // bunkier: wyrasta z gruntu i strzela w gore
    // Tylko we wnetrzu statku obcych:
    {128, 36, 3, 40}, // silnik: celuje w gracza i taranuje w poziomie
    {88, 36, 3, 40},  // smiglo: odbija sie miedzy podloga a sufitem
    {104, 36, 4, 50}, // oko: wysuwa sie z sufitu i strzela seriami
};

class minion: public Entity
{
   public:
   MinionKind kind;
   int health;
   bool fires = false;    // strzela w tej klatce
   float aim = 0;         // kierunek strzalu w radianach
   bool lands = false;    // rycerz ladowal w tej klatce
   bool explodes = false; // mina wybucha w tej klatce

   minion(MinionKind kind, const Texture &texture, float x, float y, const Entity *target)
       : kind(kind), health(MINION_TYPES[kind].health), target(target), lane(y), age(rand() % 60)
   {
     name="minion";
     Animation picture(texture, MINION_TYPES[kind].size);
     settings(picture, x, y, -90, MINION_TYPES[kind].radius); // -90: obrazek stoi prosto
     this->x = x;
     this->y = y;
     side = x < W / 2 ? 1 : -1;
     scale = anim.sprite.getScale().y;
   }

   void hurt(float power)
   {
     flash = 5;
     for (wounds += power; wounds >= 1 && health > 0; wounds--)
       health--;
   }

   void update()
   {
     age++;
     flash = max(0, flash - 1);
     float toX = target->x - x, toY = target->y - y, distance = max(1.f, hypot(toX, toY));

     if (kind == SCOUT)
     {
       lane += max(-0.5f, min(0.5f, (target->y - lane) * 0.01f));
       dx = side * 2.2f;
       dy = 0;
       y = lane + sin(age * 0.05f) * 55;
       angle = -90 + side * 6 + sin(age * 0.05f) * 6;
       fires = age % 130 == 0 && x > 0 && x < W;
       aim = atan2(toY, toX);
     }
     if (kind == HUNTER)
     {
       dx = (dx + toX / distance * 0.06f) * 0.98f; // rozpedza sie do ok. 3 na klatke
       dy = (dy + toY / distance * 0.06f) * 0.98f;
       angle = -90 + dx * 5 + sin(age * 0.2f) * 4;
     }
     if (kind == MINE)
     {
       dx = side * 1.1f;
       dy = sin(age * 0.02f) * 0.5f;
       angle += 1;
       if (fuse == 0 && distance < 190)
         fuse = FUSE;
       if (fuse > 0 && --fuse == 0)
         explodes = true;
     }
     if (kind == KNIGHT)
     {
       const float feet = GROUND - 58; // srodek rycerza stojacego na gruncie
       lands = false;
       if (y < feet)
         dy += 0.13f;
       else if (dy > 0)
       {
         y = feet;
         dx = dy = 0;
         rest = 45;
         lands = true;
       }
       else if (--rest <= 0)
       {
         side = toX > 0 ? 1 : -1;
         dx = side * min(3.4f, fabs(toX) / 90 + 1);
         dy = -min(9.6f, 5.5f + max(0.f, y - target->y) * 0.009f);
       }
       angle = -90 + dx * 4;
       turnTo(toX > 0 ? 1 : -1);
     }
     if (kind == HEAD)
     {
       lane += (150 - lane) * 0.02f;
       dx = side * 2;
       dy = 0;
       y = lane + sin(age * 0.04f) * 24;
       angle = -90 + sin(age * 0.05f) * 9;
       fires = age % 75 == 0 && x > 0 && x < W;
       aim = 1.5708f; // prosto w dol
       turnTo(side);
     }
     if (kind == BUNKER)
     {
       dx = dy = 0;
       y = max(GROUND - 24, y - 1.5f);
       int clock = age % 170;
       fires = y <= GROUND - 24 && (clock == 0 || clock == 14);
       aim = atan2(toY, toX);
       warned = clock > 135;
     }
     if (kind == MOTOR)
     {
       if (++clock > 200)
         clock = 1;
       if (clock == 1)
         side = toX > 0 ? 1 : -1;
       if (clock < AIMED)
       {
         dx = side * 1.2f;
         dy = max(-2.2f, min(2.2f, toY * 0.03f));
       }
       else if (clock < AIMED + 50)
       {
         dx = side * 11;
         dy = 0;
       }
       else
         dx *= 0.94f;
       y = max(CEILING + 45, min(GROUND - 45, y));
       angle = -90 + (clock >= AIMED - 35 && clock < AIMED ? sin(age * 1.1f) * 3 : 0); // drzy przed szarza
       warned = clock >= AIMED - 35 && clock < AIMED;
       turnTo(side);
     }
     if (kind == PROPELLER)
     {
       if (dy == 0)
         dy = rand() % 2 ? 3.2f : -3.2f;
       if (y > GROUND - R) dy = -fabs(dy);
       if (y < CEILING + R) dy = fabs(dy);
       dx = side * 2.4f;
       angle += 13;
     }
     if (kind == EYE)
     {
       dx = dy = 0;
       y = min(CEILING + 34, y + 1.5f);
       int now = age % 180;
       fires = y >= CEILING + 34 && now <= 24 && now % 12 == 0;
       aim = atan2(toY, toX) + (now / 12 - 1) * 0.2f;
       warned = now > 145;
     }
     x += dx;
     y += dy;

     // Wychodzi za brzeg w calosci, zanim wroci z drugiej strony
     if (x > W + 60) x = -60;
     if (x < -60) x = W + 60;
     if (kind < KNIGHT)
       y = max(80.f, min(H - 40.f, y));

     bool warning = (fuse > 0 && fuse / 5 % 2) || (warned && age / 5 % 2);
     anim.sprite.setColor(flash > 0 || warning ? Color(255, 110, 90) : Color::White);
   }

   private:
   static const int FUSE = 50;
   static const int AIMED = 100; // tyle klatek celuje silnik
   const Entity *target;
   float lane, side, scale;
   int age, flash = 0, fuse = 0, rest = 20, clock = 0;
   bool warned = false;

   // Wycinki patrza w lewo; direction 1 to w prawo
   void turnTo(float direction) { anim.sprite.setScale(-direction * scale, scale); }
};

// Pocisk obcych
class bolt: public Entity
{
   public:
   bolt(const Texture &texture, float x, float y, float direction, float speed) // direction w radianach
   {
     name="bolt";
     Animation picture(texture, 30);
     settings(picture, 0, 0, 0, 9);
     this->x = x;
     this->y = y;
     dx = cos(direction) * speed;
     dy = sin(direction) * speed;
   }

   void update()
   {
     x += dx;
     y += dy;
     angle += 5;
     if (x>W+20 || x<-20 || y>H+20 || y<-20 || (GROUND>0 && (y>GROUND || y<CEILING))) life=0;
   }
};
