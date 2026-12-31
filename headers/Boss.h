#pragma once

// Statek obcych na koncu gry. Czas liczony w klatkach (60/s), jak ruch reszty

#include "Main.h"
#include "Saucer.h"
#include <algorithm>
#include <math.h>

using namespace std;
using namespace sf;

class Boss
{
   public:
   enum Phase { Arriving, Hunting, Aiming, Firing, Falling, Gone };

   explicit Boss(int strength) : health(strength), maxHealth(strength), x(W / 2), y(-120) {}

   // Zwraca true w klatce, w ktorej zaczyna sie nowa faza
   bool update(float playerX, float playerY)
   {
     age++;
     timer++;
     flash = max(0, flash - 1);

     if (phase == Falling)
     {
       fallSpeed += 0.07f;
       y += fallSpeed;
       x += 1.5f;
       tilt += 0.45f;
       return y > H + 200 && enter(Gone);
     }

     // Trzyma sie nad graczem; podczas strzalu prawie stoi
     float limit = phase == Firing ? 0.6f : phase == Aiming ? 1 : angry() ? 4 : 2.8f;
     float goalX = min(W - 170, max(170.f, playerX)), goalY = min(330.f, max(140.f, playerY - 330));
     speedX += (max(-limit, min(limit, (goalX - x) * 0.03f)) - speedX) * 0.06f;
     x += speedX;
     y += max(-2.f, min(2.f, (goalY - y) * 0.03f)) + sin(age * 0.05f) * 0.5f;
     tilt = speedX * 2.5f + sin(age * 0.035f) * 3;

     switch (phase)
     {
     case Arriving: return timer > 130 && enter(Hunting);
     case Hunting:
       if (timer < (angry() ? 80 : 140))
         return false;
       aim = atan2(playerX - x, playerY - muzzleY()); // 0 to prosto w dol
       aim = max(-MAX_AIM, min(MAX_AIM, aim));
       return enter(Aiming);
     case Aiming: return timer > (angry() ? 45 : 60) && enter(Firing);
     case Firing: return timer > 80 && enter(Hunting);
     default: return false;
     }
   }

   // Trafienie pociskiem; true, gdy statek wlasnie zostal zniszczony. Podczas wlotu nic mu nie szkodzi
   bool hit()
   {
     if (phase == Arriving)
       return false;
     flash = 5;
     return --health == 0 && enter(Falling);
   }

   // Elipsa talerza powiekszona o margin
   bool touches(float px, float py, float margin) const
   {
     float dx = (px - x) / (138 + margin), dy = (py - y) / (52 + margin);
     return alive() && dx * dx + dy * dy < 1;
   }

   bool beamHits(float px, float py, float radius) const
   {
     if (phase != Firing)
       return false;
     float dx = px - x, dy = py - muzzleY();
     float side = dx * cos(aim) - dy * sin(aim), along = dx * sin(aim) + dy * cos(aim);
     return along > 0 && fabs(side) < 14 + (BEAM_HALF - 14) * along / BEAM_LENGTH + radius;
   }

   void draw(RenderTarget &target, const Poster &saucer, const Poster &beam) const
   {
     if (phase == Aiming || phase == Firing)
     {
       // Snop rysuje sie prosto w dol, obraca go widok
       const View normal = target.getView();
       View view = normal;
       Transform turn;
       turn.rotate(aim / DEGTORAD);
       Vector2f muzzle(x, muzzleY());
       view.setCenter(muzzle + turn.transformPoint(normal.getCenter() - muzzle));
       view.rotate(aim / DEGTORAD);
       target.setView(view);
       if (phase == Firing)
         drawBeam(target, beam, x, muzzleY(), muzzleY() + BEAM_LENGTH, BEAM_HALF, age / 60.f);
       else // ostrzezenie: czerwony slad tam, gdzie zaraz uderzy
       {
         float ground = muzzleY() + BEAM_LENGTH;
         drawPolygon(target, {{x - 14, muzzleY()}, {x + 14, muzzleY()}, {x + BEAM_HALF, ground}, {x - BEAM_HALF, ground}},
                     Color(RED.r, RED.g, RED.b, timer / 6 % 2 ? 110 : 45));
         for (int side : {-1, 1})
           drawPolygon(target, {{x + side * 14 - 1, muzzleY()}, {x + side * 14 + 1, muzzleY()},
                                {x + side * BEAM_HALF + 2, ground}, {x + side * BEAM_HALF - 2, ground}}, GOLD);
       }
       target.setView(normal);
       drawGlow(target, x, muzzleY(), 90, phase == Firing ? Color(220, 200, 120) : Color(170, 40, 20));
     }
     drawSaucer(target, saucer, x, y, 0.42f, tilt, age / 60.f, flash > 0 ? Color(255, 130, 110) : Color::White);
   }

   bool angry() const { return health * 2 <= maxHealth; }
   bool alive() const { return phase < Falling; }

   Phase phase = Arriving;
   int health, maxHealth;
   float x, y, tilt = 0;

   private:
   static constexpr float MAX_AIM = 1; // radiany w kazda strone
   static constexpr float BEAM_LENGTH = 1500;
   static constexpr float BEAM_HALF = 150;

   float muzzleY() const { return y + 30; }

   bool enter(Phase next)
   {
     phase = next;
     timer = 0;
     return true;
   }

   int age = 0, timer = 0, flash = 0;
   float speedX = 0, fallSpeed = 0, aim = 0;
};
