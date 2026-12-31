#pragma once

// Wspolna czesc bossow: akty, zdrowie, wachlarze pociskow i snop swiatla.
// Czas liczony w klatkach (60/s), jak ruch reszty

#include "Main.h"
#include "Board.h"
#include "Saucer.h"
#include "Settings.h"
#include <algorithm>
#include <math.h>
#include <stdlib.h>
#include <vector>

using namespace std;
using namespace sf;

class Boss
{
   public:
   enum Move
   {
     Arriving, Resting,
     Beam,    // snop w miejsce, w ktorym byl gracz
     Rocks,   // asteroidy
     Volley,  // serie pociskow w wachlarzu
     Charge,  // taran przez cala plansze
     Call,    // wezwanie mini przeciwnikow
     Ring,    // pierscienie pociskow
     Sweep,   // snop zamiatajacy cala plansze
     Stomp,   // skok i fala uderzeniowa po gruncie
     Spiral,  // pociski z wirujacych silnikow
     Spin,    // wiatrak: silniki wysuwaja sie i wiruja
     Lanes,   // silniki przelatuja przez plansze kilkoma pasami
     Comet,   // gwiazda przelatuje przez plansze jak kometa
     Changing, Falling, Gone
   };

   // Rozkaz dla gry: co ma sie pojawic na planszy
   struct Order
   {
     enum Kind { Bolt, Rock, Scout, Hunter, Knight, Motor, Propeller } kind;
     float x, y, direction, speed;
   };

   struct Words
   {
     const char *russian, *english;
   };

   Boss(const Challenge &level, int strength, float x, float y, int acts = 3) : acts(acts), level(level), health(strength), maxHealth(strength), x(x), y(y) {}
   virtual ~Boss() {}

   // helpers: ilu mini przeciwnikow jest juz na planszy. Zwraca true, gdy zaczyna sie nowy ruch
   virtual bool update(float playerX, float playerY, int helpers) = 0;
   virtual bool touches(float px, float py, float margin) const = 0;
   virtual void draw(RenderTarget &target, const BoardArt &art) const = 0;
   virtual const char *name() const = 0;
   virtual Words changeWords() const = 0; // komunikat na koniec obecnego aktu

   // Trafienie pociskiem; false, gdy boss jest akurat nietykalny
   bool hit()
   {
     if (!vulnerable())
       return false;
     flash = 5;
     health--;
     if (health == 0)
       enter(Falling);
     else if (health * acts <= maxHealth * (acts - 1 - act))
       enter(Changing);
     return true;
   }

   // Pojedyncze strzaly miedzy pociskami i w trakcie innych atakow; przed strzalem zapala sie blysk
   void harass(float playerX, float playerY)
   {
     if (!level.harassEvery || !vulnerable())
     {
       harassClock = 0;
       return;
     }
     if (++harassClock < level.harassEvery)
       return;
     harassClock = 0;
     fan(Order::Bolt, gun(), playerX, playerY, act > 0 ? 3 : 1, 0.2f, 4.2f);
   }

   void drawHarass(RenderTarget &target) const
   {
     const int left = level.harassEvery - harassClock;
     if (harassClock > 0 && left < HARASS_WARNING)
       drawGlow(target, gun().x, gun().y, 30 + 2.5f * (HARASS_WARNING - left), Color(70, 200, 80));
   }

   bool vulnerable() const { return alive() && move != Arriving && move != Changing; }
   bool alive() const { return move < Falling; }
   bool beamOn() const { return (move == Beam || move == Sweep) && timer > level.warning; }

   bool beamHits(float px, float py, float radius) const
   {
     float dx = px - muzzle().x, dy = py - muzzle().y;
     for (int i = 0; beamOn() && i < beams(); i++)
     {
       float angle = aim + i * 2 * HALF_TURN / beams();
       float side = dx * cos(angle) - dy * sin(angle), along = dx * sin(angle) + dy * cos(angle);
       if (along > 0 && fabs(side) < 14 + (BEAM_HALF - 14) * along / BEAM_LENGTH + radius)
         return true;
     }
     return false;
   }

   const int acts;
   const Challenge &level;

   Move move = Arriving;
   int health, maxHealth;
   int act = 0; // od 0 do acts - 1
   float x, y, tilt = 0;
   vector<Order> orders; // rozkazy z ostatniej klatki
   bool slams = false;   // w tej klatce uderzyl w grunt

   protected:
   static constexpr float HALF_TURN = 3.1415927f;
   static constexpr float SWEEP_ANGLE = 1;
   static const int SWEEP_TIME = 150;
   static const int HARASS_WARNING = 26;
   static const int LOOK_CHANGE = 60;
   static constexpr float BEAM_LENGTH = 1600;
   static constexpr float BEAM_HALF = 150;

   virtual Vector2f muzzle() const = 0; // skad swieci snop
   virtual Vector2f gun() const { return muzzle(); } // a skad leca pojedyncze strzaly
   virtual int beams() const { return 1; } // rozchodza sie rowno dookola

   // Akt, ktorego wyglad teraz rysowac: nowy wychodzi spod wybuchow w polowie przemiany
   int look() const { return act + (move == Changing && timer > LOOK_CHANGE); }

   bool enter(Move next)
   {
     move = next;
     timer = 0;
     return true;
   }

   // Losuje atak z puli aktu, nigdy dwa razy ten sam z rzedu
   void pickAttack(const vector<Move> &pool, int helpers)
   {
     vector<Move> fresh;
     for (Move attack : pool)
       if (attack != last && !(attack == Call && helpers > 1))
         fresh.push_back(attack);
     last = fresh[rand() % fresh.size()];
   }

   // Celuje snopem w gracza; 0 to prosto w dol
   void aimBeam(float playerX, float playerY)
   {
     aim = max(-MAX_AIM, min(MAX_AIM, float(atan2(playerX - muzzle().x, playerY - muzzle().y))));
   }

   // Zamiatanie zaczyna z dalszej strony, zeby gracz mial czas
   void aimSweep(float playerX)
   {
     sweepSide = playerX > muzzle().x ? 1 : -1;
     aim = -sweepSide * SWEEP_ANGLE;
   }

   void turnSweep()
   {
     if (timer > level.warning)
       aim += sweepSide * 2 * SWEEP_ANGLE / SWEEP_TIME;
   }

   // Wachlarz z punktu wymierzony w gracza; spread to radiany miedzy pociskami
   void fan(Order::Kind kind, Vector2f from, float playerX, float playerY, int count, float spread, float speed)
   {
     float direction = atan2(playerY - from.y, playerX - from.x);
     for (int i = 0; i < count; i++)
       orders.push_back({kind, from.x, from.y, direction + (i - (count - 1) / 2.f) * spread, speed});
   }

   void ring(Vector2f from, int count, float shift)
   {
     count += level.moreBolts;
     for (int i = 0; i < count; i++)
       orders.push_back({Order::Bolt, from.x, from.y, (i + shift) * 6.2831853f / count, 3.4f});
   }

   // Migajacy na czerwono pas, przez ktory przeleci taran
   void drawLane(RenderTarget &target, float middle, float half) const
   {
     drawPolygon(target, {{-20, middle - half}, {W + 20, middle - half}, {W + 20, middle + half}, {-20, middle + half}},
                 Color(RED.r, RED.g, RED.b, timer / 6 % 2 ? 120 : 50));
     for (int side : {-1, 1})
       drawPolygon(target, {{-20, middle + side * half - 2}, {W + 20, middle + side * half - 2},
                            {W + 20, middle + side * half + 2}, {-20, middle + side * half + 2}}, GOLD);
   }

   void drawAimed(RenderTarget &target, const Poster &beam) const
   {
     for (int i = 0; i < beams(); i++)
       drawOneBeam(target, beam, aim + i * 2 * HALF_TURN / beams());
     drawGlow(target, muzzle().x, muzzle().y, 90, beamOn() ? Color(220, 200, 120) : Color(170, 40, 20));
   }

   // Snop albo czerwone ostrzezenie. Rysuje sie prosto w dol, obraca go widok
   void drawOneBeam(RenderTarget &target, const Poster &beam, float aim) const
   {
     const View normal = target.getView();
     View view = normal;
     Transform turn;
     turn.rotate(aim / DEGTORAD);
     const Vector2f from = muzzle();
     view.setCenter(from + turn.transformPoint(normal.getCenter() - from));
     view.rotate(aim / DEGTORAD);
     target.setView(view);
     const float ground = from.y + BEAM_LENGTH;
     if (beamOn())
       drawBeam(target, beam, from.x, from.y, ground, BEAM_HALF, age / 60.f);
     else
     {
       drawPolygon(target, {{from.x - 14, from.y}, {from.x + 14, from.y}, {from.x + BEAM_HALF, ground}, {from.x - BEAM_HALF, ground}},
                   Color(RED.r, RED.g, RED.b, timer / 6 % 2 ? 110 : 45));
       for (int side : {-1, 1})
         drawPolygon(target, {{from.x + side * 14 - 1, from.y}, {from.x + side * 14 + 1, from.y},
                              {from.x + side * BEAM_HALF + 2, ground}, {from.x + side * BEAM_HALF - 2, ground}}, GOLD);
     }
     target.setView(normal);
   }

   Move last = Arriving;
   int age = 0, timer = 0, flash = 0, harassClock = 0;
   float aim = 0;
   int sweepSide = 1;

   private:
   static constexpr float MAX_AIM = 1; // radiany w kazda strone
};
