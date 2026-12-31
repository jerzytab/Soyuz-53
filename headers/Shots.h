#pragma once

// Strzaly to wycinki z plakatow, poruszane jak w animacji poklatkowej: pociski, blysk przy lufie i dym na koncu lotu.
// Kazdy obrazek to pasek czterech klatek, narysowanych dwa razy wiekszych niz na planszy

#include "Commander.h"
#include "Poster.h"
#include <math.h>
#include <vector>

using namespace std;
using namespace sf;

struct ShotArt
{
    Poster bullets[COMMANDER_COUNT] = {{"shots/sokol.png"}, {"shots/molniya.png"}, {"shots/bronya.png"}, {"shots/iskra.png"}};
    Poster flash{"shots/flash.png"}, pop{"shots/pop.png"};
};

// Jedna z czterech klatek; x, y to srodek
inline void drawFrame(RenderTarget &target, const Poster &strip, int frame, float x, float y, float angle, float scaleX, float scaleY)
{
    const int width = strip.width() / 4, height = strip.height();
    Sprite sprite(strip.texture, IntRect(frame % 4 * width, 0, width, height));
    sprite.setOrigin(width / 2.f, height / 2.f);
    sprite.setPosition(x, y);
    sprite.setRotation(angle);
    sprite.setScale(scaleX / 2, scaleY / 2);
    target.draw(sprite);
}

// Pocisk wyskakuje z lufy rozciagniety, w locie sprezynuje, a przed koncem zasiegu maleje. left: klatki do konca; 0 - bez konca
inline void drawShot(RenderTarget &target, const ShotArt &art, int look, float x, float y, float angle, float size, int age, int left)
{
    const float born = min(1.f, (age + 2) / 6.f), fading = left > 0 ? min(1.f, (left + 3) / 9.f) : 1;
    const float side = cos(angle * DEGTORAD) < 0 ? -1 : 1; // samolot nie lata do gory kolami
    drawFrame(target, art.bullets[look], age / 3, x, y, angle,
              size * fading * (1.2f - 0.2f * born), side * size * fading * (0.6f + 0.4f * born));
}

// Krotkie efekty w miejscu, w ktorym pocisk trafil albo zgasl
class Pops
{
   public:
   void add(float x, float y, float size) { pops.push_back({x, y, size, float(rand() % 360), 0}); }

   void update()
   {
     for (Pop &pop : pops)
       pop.age++;
     while (!pops.empty() && pops.front().age >= LIFE)
       pops.erase(pops.begin());
   }

   void draw(RenderTarget &target, const ShotArt &art) const
   {
     for (const Pop &pop : pops)
       drawFrame(target, art.pop, pop.age * 4 / LIFE, pop.x, pop.y, pop.angle, pop.size, pop.size);
   }

   private:
   static const int LIFE = 14; // klatki
   struct Pop
   {
     float x, y, size, angle;
     int age;
   };
   vector<Pop> pops;
};
