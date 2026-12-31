#pragma once

// Statek obcych na koncu gry: trzy akty, kazdy z wlasnymi atakami i zapowiedzia przed ciosem.
// Czas liczony w klatkach (60/s), jak ruch reszty

#include "Main.h"
#include "Saucer.h"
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
     Rocks,   // rzut asteroidami
     Volley,  // trzy serie pociskow w wachlarzu
     Charge,  // taran przez cala plansze
     Call,    // wezwanie mini przeciwnikow
     Ring,    // pierscienie pociskow
     Sweep,   // snop zamiatajacy cala plansze
     Changing, Falling, Gone
   };

   // Rozkaz dla gry: co ma sie pojawic na planszy
   struct Order
   {
     enum Kind { Bolt, Rock, Scout, Hunter } kind;
     float x, y, direction, speed;
   };

   explicit Boss(int strength) : health(strength), maxHealth(strength), x(W / 2), y(-140) {}

   // helpers: ilu mini przeciwnikow jest juz na planszy. Zwraca true, gdy zaczyna sie nowy ruch
   bool update(float playerX, float playerY, int helpers)
   {
     orders.clear();
     age++;
     timer++;
     flash = max(0, flash - 1);

     switch (move)
     {
     case Arriving:
       hover(playerX, playerY, 1);
       return timer > 130 && enter(Resting);

     case Resting:
       hover(playerX, playerY, 2.8f + act * 0.6f);
       return timer > 85 - act * 15 && enter(chooseAttack(playerX, playerY, helpers));

     case Beam:
       hover(playerX, playerY, 0.7f);
       return timer > BEAM_WARNING + 75 && enter(Resting);

     case Sweep:
       hover(W / 2, playerY, 1);
       if (timer > BEAM_WARNING)
         aim += sweepSide * 2 * SWEEP_ANGLE / SWEEP_TIME;
       return timer > BEAM_WARNING + SWEEP_TIME && enter(Resting);

     case Rocks:
       hover(playerX, playerY, 1.5f);
       if (timer == 35)
         fan(Order::Rock, playerX, playerY, 2 + act, 0.5f, 4);
       return timer > 60 && enter(Resting);

     case Volley:
       hover(playerX, playerY, 1.5f);
       if (timer == 40 || timer == 70 || timer == 100)
         fan(Order::Bolt, playerX, playerY, act > 0 ? 5 : 3, 0.24f, 4.6f);
       return timer > 120 && enter(Resting);

     case Call:
       hover(playerX, playerY, 1);
       if (timer == 40)
         for (int side : {-1, 1})
           orders.push_back({act == 1 ? Order::Scout : Order::Hunter, x + side * 110, y + 20, 0, 0});
       return timer > 70 && enter(Resting);

     case Ring:
       hover(W / 2, 250, 2);
       if (timer == 45 || timer == 85 || timer == 125)
         for (int i = 0; i < 14; i++)
           orders.push_back({Order::Bolt, x, y, (i + timer / 40 * 0.5f) * 6.2831853f / 14, 3.4f});
       return timer > 150 && enter(Resting);

     case Charge:
       charge(playerY);
       return timer > CHARGE_START && (x < -OUTSIDE || x > W + OUTSIDE) && comeBack();

     case Changing:
       speedX *= 0.9f;
       tilt = sin(age * 0.9f) * 9;
       y += (240 - y) * 0.03f;
       x += (max(170.f, min(W - 170, x)) - x) * 0.05f;
       if (timer < CHANGE_TIME)
         return false;
       act++;
       return enter(Resting);

     case Falling:
       fallSpeed += 0.07f;
       y += fallSpeed;
       x += 1.5f;
       tilt += 0.45f;
       return y > H + 260 && enter(Gone);

     default: return false;
     }
   }

   // Trafienie pociskiem; false, gdy statek jest akurat nietykalny
   bool hit()
   {
     if (!vulnerable())
       return false;
     flash = 5;
     health--;
     if (health == 0)
       enter(Falling);
     else if (health * ACTS <= maxHealth * (ACTS - 1 - act))
       enter(Changing);
     return true;
   }

   bool vulnerable() const { return alive() && move != Arriving && move != Changing; }
   bool alive() const { return move < Falling; }

   // Elipsa talerza powiekszona o margin; w trzecim akcie takze maska nad nim
   bool touches(float px, float py, float margin) const
   {
     auto inside = [&](float middle, float a, float b)
     {
       float dx = (px - x) / (a + margin), dy = (py - middle) / (b + margin);
       return dx * dx + dy * dy < 1;
     };
     return alive() && (inside(y, 138, 52) || (act == 2 && inside(y - 80, 58, 95)));
   }

   bool beamOn() const { return (move == Beam || move == Sweep) && timer > BEAM_WARNING; }

   bool beamHits(float px, float py, float radius) const
   {
     if (!beamOn())
       return false;
     float dx = px - x, dy = py - muzzleY();
     float side = dx * cos(aim) - dy * sin(aim), along = dx * sin(aim) + dy * cos(aim);
     return along > 0 && fabs(side) < 14 + (BEAM_HALF - 14) * along / BEAM_LENGTH + radius;
   }

   void draw(RenderTarget &target, const Poster &saucer, const Poster &beam, const Poster &mask) const
   {
     if (move == Charge && timer > CHARGE_AIM && timer < CHARGE_START + 25) // tor tarana
     {
       Color lane(RED.r, RED.g, RED.b, timer / 6 % 2 ? 120 : 50);
       drawPolygon(target, {{-20, lineY - 58}, {W + 20, lineY - 58}, {W + 20, lineY + 58}, {-20, lineY + 58}}, lane);
       for (int side : {-1, 1})
         drawPolygon(target, {{-20, lineY + side * 58 - 2}, {W + 20, lineY + side * 58 - 2},
                              {W + 20, lineY + side * 58 + 2}, {-20, lineY + side * 58 + 2}}, GOLD);
     }
     if (move == Beam || move == Sweep)
       drawAimed(target, beam);
     if ((move == Volley || move == Ring || move == Call || move == Rocks) && timer < 45) // zbiera sily
       drawGlow(target, x, y, 60 + timer * 3.5f, move == Call ? Color(170, 120, 30) : Color(60, 170, 70));

     const Color tint = flash > 0 ? Color(255, 130, 110) : Color::White;
     const bool unmasking = move == Changing && act == 1;
     if (act < 2 && !unmasking)
     {
       drawSaucer(target, saucer, x, y, SCALE, tilt, age / 60.f, tint);
       return;
     }

     // Trzeci akt: kopula odpadla, a spod niej wyszla maska
     float out = unmasking ? min(1.f, timer / 70.f) : 1;
     Sprite face(mask.texture);
     face.setOrigin(mask.width() / 2, mask.height());
     face.setPosition(x, y + 40);
     face.setScale(0.31f, 0.31f * (0.35f + 0.65f * out));
     face.setRotation(tilt * 0.6f + sin(age * 0.06f) * 4);
     face.setColor(tint);
     target.draw(face);
     for (int side : {-1, 1}) // zarzace sie oczy
     {
       Vector2f eye = face.getTransform().transformPoint(mask.width() / 2 + 3 + side * 53, mask.height() / 2 - 84);
       drawGlow(target, eye.x, eye.y, 20, Color(235 * out, 45 * out, 15 * out));
     }
     drawPart(target, saucer, IntRect(0, DOME, saucer.width(), saucer.height() - DOME), x, y, tilt, tint);
     if (unmasking)
       drawPart(target, saucer, IntRect(0, 0, saucer.width(), DOME), x + timer * 2.5f, y - timer * 5.f, tilt + timer * 5, tint);
   }

   static const int ACTS = 3;

   Move move = Arriving;
   int health, maxHealth;
   int act = 0; // 0-2
   float x, y, tilt = 0;
   vector<Order> orders; // rozkazy z ostatniej klatki

   private:
   static constexpr float SCALE = 0.42f;
   static const int DOME = 180; // tyle pikseli od gory obrazka zajmuje kopula
   static constexpr float MAX_AIM = 1; // radiany w kazda strone
   static constexpr float SWEEP_ANGLE = 1;
   static const int SWEEP_TIME = 150;
   static const int BEAM_WARNING = 60;
   static constexpr float BEAM_LENGTH = 1600;
   static constexpr float BEAM_HALF = 150;
   static const int CHARGE_AIM = 45, CHARGE_START = 105; // koniec celowania i poczatek szarzy
   static constexpr float OUTSIDE = 175;
   static const int CHANGE_TIME = 120;

   float muzzleY() const { return y + 30; }

   bool enter(Move next)
   {
     move = next;
     timer = 0;
     return true;
   }

   // Trzyma sie nad gola; limit to najwieksza predkosc w bok
   void hover(float overX, float playerY, float limit)
   {
     float goalX = min(W - 170, max(170.f, overX)), goalY = min(330.f, max(act == 2 ? 210.f : 150.f, playerY - 330));
     speedX += (max(-limit, min(limit, (goalX - x) * 0.03f)) - speedX) * 0.06f;
     x += speedX;
     y += max(-2.f, min(2.f, (goalY - y) * 0.03f)) + sin(age * 0.05f) * 0.5f;
     tilt = speedX * 2.5f + sin(age * 0.035f) * 3;
   }

   // Losuje atak z puli aktu, nigdy dwa razy ten sam z rzedu
   Move chooseAttack(float playerX, float playerY, int helpers)
   {
     const vector<Move> pools[ACTS] = {{Beam, Rocks, Volley}, {Charge, Call, Volley, Beam}, {Ring, Sweep, Call, Charge}};
     vector<Move> pool;
     for (Move attack : pools[act])
       if (attack != last && !(attack == Call && helpers > 1))
         pool.push_back(attack);
     last = pool[rand() % pool.size()];

     if (last == Beam)
     {
       aim = atan2(playerX - x, playerY - muzzleY()); // 0 to prosto w dol
       aim = max(-MAX_AIM, min(MAX_AIM, aim));
     }
     if (last == Sweep) // zaczyna z dalszej strony, zeby gracz mial czas
     {
       sweepSide = playerX > x ? 1 : -1;
       aim = -sweepSide * SWEEP_ANGLE;
     }
     if (last == Charge)
       chargeSide = playerX > W / 2 ? 1 : -1; // odlatuje na przeciwny brzeg
     return last;
   }

   // Wachlarz wymierzony w gracza; spread to radiany miedzy pociskami
   void fan(Order::Kind kind, float playerX, float playerY, int count, float spread, float speed)
   {
     float direction = atan2(playerY - y, playerX - x);
     for (int i = 0; i < count; i++)
       orders.push_back({kind, x, y, direction + (i - (count - 1) / 2.f) * spread, speed});
   }

   void charge(float playerY)
   {
     if (timer <= CHARGE_AIM)
       lineY = max(170.f, min(H - 90.f, playerY));
     if (timer < CHARGE_START)
     {
       float goalX = chargeSide > 0 ? 60 : W - 60; // przyczaja sie przy brzegu
       x += max(-13.f, min(13.f, (goalX - x) * 0.07f));
       y += (lineY - y) * 0.08f;
       tilt = -chargeSide * 8 + sin(age * 0.8f) * 3;
     }
     else
     {
       x += chargeSide * min(17.f, (timer - CHARGE_START) * 0.6f);
       y += (lineY - y) * 0.2f;
       tilt = chargeSide * 12;
     }
   }

   bool comeBack()
   {
     x = W / 2;
     y = -140;
     speedX = 0;
     return enter(Resting);
   }

   // Snop albo czerwone ostrzezenie. Rysuje sie prosto w dol, obraca go widok
   void drawAimed(RenderTarget &target, const Poster &beam) const
   {
     const View normal = target.getView();
     View view = normal;
     Transform turn;
     turn.rotate(aim / DEGTORAD);
     Vector2f muzzle(x, muzzleY());
     view.setCenter(muzzle + turn.transformPoint(normal.getCenter() - muzzle));
     view.rotate(aim / DEGTORAD);
     target.setView(view);
     const float ground = muzzleY() + BEAM_LENGTH;
     if (beamOn())
       drawBeam(target, beam, x, muzzleY(), ground, BEAM_HALF, age / 60.f);
     else
     {
       drawPolygon(target, {{x - 14, muzzleY()}, {x + 14, muzzleY()}, {x + BEAM_HALF, ground}, {x - BEAM_HALF, ground}},
                   Color(RED.r, RED.g, RED.b, timer / 6 % 2 ? 110 : 45));
       for (int side : {-1, 1})
         drawPolygon(target, {{x + side * 14 - 1, muzzleY()}, {x + side * 14 + 1, muzzleY()},
                              {x + side * BEAM_HALF + 2, ground}, {x + side * BEAM_HALF - 2, ground}}, GOLD);
     }
     target.setView(normal);
     drawGlow(target, x, muzzleY(), 90, beamOn() ? Color(220, 200, 120) : Color(170, 40, 20));
   }

   // Kawalek talerza obracany wokol srodka calego statku
   void drawPart(RenderTarget &target, const Poster &saucer, IntRect part, float px, float py, float angle, Color tint) const
   {
     Sprite piece(saucer.texture, part);
     piece.setOrigin(saucer.width() / 2, saucer.height() / 2 - part.top);
     piece.setPosition(px, py);
     piece.setScale(SCALE, SCALE);
     piece.setRotation(angle);
     piece.setColor(tint);
     target.draw(piece);
   }

   Move last = Arriving;
   int age = 0, timer = 0, flash = 0;
   float speedX = 0, fallSpeed = 0, aim = 0, lineY = 0;
   int sweepSide = 1, chargeSide = 1;
};
