#pragma once

// Mini przeciwnicy i pociski obcych. Czas liczony w klatkach (60/s)

#include "Main.h"
#include "Asteroid.h"
#include <math.h>
#include <stdlib.h>

using namespace std;
using namespace sf;

enum MinionKind { SCOUT, HUNTER, MINE };

struct MinionType
{
    float size, radius; // dluzszy bok obrazka i promien kolizji
    int health, points;
};
const MinionType MINION_TYPES[3] = {
    {104, 30, 2, 30}, // zwiadowca: leci falujac i strzela
    {92, 28, 2, 40},  // lowca: maska, ktora goni gracza
    {66, 22, 1, 20},  // mina: wybucha odlamkami, gdy gracz jest blisko
};

class minion: public Entity
{
   public:
   MinionKind kind;
   int health;
   bool fires = false;    // zwiadowca strzela w tej klatce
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
   }

   void hurt()
   {
     flash = 5;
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
     x += dx;
     y += dy;

     // Wychodzi za brzeg w calosci, zanim wroci z drugiej strony
     if (x > W + 60) x = -60;
     if (x < -60) x = W + 60;
     y = max(80.f, min(H - 40.f, y));

     bool warning = fuse > 0 && fuse / 5 % 2;
     anim.sprite.setColor(flash > 0 || warning ? Color(255, 110, 90) : Color::White);
   }

   private:
   static const int FUSE = 50;
   const Entity *target;
   float lane, side;
   int age, flash = 0, fuse = 0;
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
     if (x>W+20 || x<-20 || y>H+20 || y<-20) life=0;
   }
};
