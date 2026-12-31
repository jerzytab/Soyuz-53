#pragma once

// Finalowy boss: serce statku obcych, czyli gwiazda z pieciu silnikow. Wisi posrodku maszynowni,
// a w ostatnim akcie peka na nim tarcza i zostaje plonaca gwiazda betlejemska

#include "Boss.h"

using namespace std;
using namespace sf;

class HeartBoss: public Boss
{
   public:
   explicit HeartBoss(int strength) : Boss(strength, W + 320, MIDDLE) {}

   const char *name() const override { return "СЕРДЦЕ ЗВЕЗДЫ"; }
   Words changeWords() const override
   {
     if (act == 0)
       return {"МОТОРЫ НА ПОЛНУЮ МОЩЬ!", "Its engines are at full power!"};
     return {"СЕРДЦЕ ГОРИТ!", "Its heart is on fire!"};
   }

   bool update(float playerX, float playerY, int helpers) override
   {
     orders.clear();
     age++;
     timer++;
     flash = max(0, flash - 1);
     if (move < Falling)
     {
       bool still = move == Spin || move == Lanes || move == Sweep || move == Changing;
       float goalX = W / 2 + (still ? 0 : sin(age * 0.009f) * W * 0.14f), goalY = MIDDLE + (still ? 0 : sin(age * 0.014f) * 75);
       x += max(-6.f, min(6.f, (goalX - x) * 0.03f));
       y += (goalY - y) * 0.03f;
     }
     turnMotors();

     switch (move)
     {
     case Arriving:
       return timer > 160 && enter(Resting);

     case Resting:
       return timer > 68 - act * 12 && enter(chooseAttack(playerX, playerY, helpers));

     case Beam:
       return timer > BEAM_WARNING + 65 && enter(Resting);

     case Sweep: // dwa snopy, jak wskazowki zegara
       if (timer > BEAM_WARNING)
         aim += sweepSide * 0.011f;
       return timer > BEAM_WARNING + 200 && enter(Resting);

     case Spiral:
       if (timer >= 45 && timer % (act == 2 ? 10 : 12) == 0)
         for (int i = 0; i < motors(); i++)
         {
           Vector2f nose = motorAt(i, reach + 70);
           orders.push_back({Order::Bolt, nose.x, nose.y, direction(i) * DEGTORAD, 3.7f});
         }
       return timer > 160 && enter(Resting);

     case Ring:
       if (timer == 45 || timer == 85 || timer == 125)
         ring({x, y}, 15, timer / 40 * 0.5f);
       return timer > 150 && enter(Resting);

     case Call:
       if (timer == 40)
         orders.push_back({act == 0 || rand() % 2 ? Order::Motor : Order::Propeller, playerX > W / 2 ? -55 : W + 55, playerY, 0, 0});
       return timer > 70 && enter(Resting);

     case Spin:
       return timer > SPIN_START + 130 && enter(Resting);

     case Lanes:
       laneX += timer > LANES_START ? laneSide * 15 : 0;
       return timer > LANES_START && (laneX < -400 || laneX > W + 400) && enter(Resting);

     case Changing:
       tilt = sin(age * 0.9f) * 6;
       if (timer < CHANGE_TIME)
         return false;
       tilt = 0;
       act++;
       return enter(Resting);

     case Falling: // silniki odpadaja, a gwiazda spada i gasnie
       fallSpeed += 0.06f;
       y += fallSpeed;
       tilt += 1.5f;
       return y > H + 260 && enter(Gone);

     default: return false;
     }
   }

   bool touches(float px, float py, float margin) const override
   {
     if (!alive())
       return false;
     if (hypot(px - x, py - y) < CORE + margin)
       return true;
     auto motorHit = [&](float mx, float my, float angle) // silnik to dwa kola, przednie i tylne
     {
       for (int part : {-1, 1})
         if (hypot(px - mx - cos(angle) * 34 * part, py - my - sin(angle) * 34 * part) < 40 + margin)
           return true;
       return false;
     };
     if (flying())
     {
       for (float lane : lanes)
         if (motorHit(laneX, lane, 0))
           return true;
       return false;
     }
     if (reach > SPIN_REACH + 20) // odlatuja za plansze albo wracaja
       return false;
     for (int i = 0; i < motors(); i++)
       if (motorHit(motorAt(i, reach).x, motorAt(i, reach).y, direction(i) * DEGTORAD))
         return true;
     return false;
   }

   void draw(RenderTarget &target, const BoardArt &art) const override
   {
     if (move == Spin && timer < SPIN_START)
       drawDanger(target);
     if (move == Lanes && timer < LANES_START + 20)
       for (float lane : lanes)
         drawLane(target, lane, 48);
     if (move == Beam || move == Sweep)
       drawAimed(target, art.beam);
     if ((move == Spiral || move == Ring || move == Call) && timer < 45)
       drawGlow(target, x, y, 110 + timer * 3.5f, move == Call ? Color(170, 120, 30) : Color(60, 170, 70));

     const Color tint = flash > 0 ? Color(255, 130, 110) : Color::White;
     if (flying())
       for (float lane : lanes)
       {
         drawFlame(target, laneX, lane, laneSide > 0 ? 0 : 180, 1.7f);
         drawMotor(target, art.motor, laneX, lane, laneSide > 0 ? 0 : 180, 1, tint);
       }

     const bool cracking = move == Changing && act == 1;
     if (act < 2 && !cracking)
     {
       drawHeart(target, art.core, art.motor, x, y, spin + tilt, reach, motors(), 1, tint);
       drawGlow(target, x, y, 34 + 6 * sin(age * 0.12f), Color(230, 60, 30));
       return;
     }

     // Tarcza odpada, a w srodku plonie gwiazda
     drawGlow(target, x, y, 210 + 25 * sin(age * 0.13f), Color(190, 95, 25));
     for (int i = 0; i < motors(); i++)
       drawMotor(target, art.motor, motorAt(i, reach).x, motorAt(i, reach).y, direction(i), 1, tint);
     const int rays = 5;
     for (float part : {1.f, 0.72f}) // jezyki ognia za tarcza gwiazdy
       for (int i = 0; i < rays * 2; i++)
       {
         float a = age * 0.02f + i * HALF_TURN / rays, length = (112 + 16 * sin(age * 0.3f + i * 2)) * part;
         drawPolygon(target, {{x + cos(a - 0.3f) * 62, y + sin(a - 0.3f) * 62}, {x + cos(a) * length, y + sin(a) * length},
                              {x + cos(a + 0.3f) * 62, y + sin(a + 0.3f) * 62}}, part == 1 ? RED : GOLD);
       }
     art.star.drawMiddle(target, x, y, 1.02f, age * 1.2f + tilt);
     drawGlow(target, x, y, 80, flash > 0 ? Color(200, 60, 40) : Color(110, 70, 20));
     if (cracking)
       for (int side : {-1, 1}) // dwie polowki tarczy
       {
         const int half = art.core.width() / 2;
         Sprite shell(art.core.texture, IntRect(side < 0 ? 0 : half, 0, half, art.core.height()));
         shell.setOrigin(side < 0 ? half : 0, half);
         shell.setPosition(x + side * timer * 2.5f, y + timer * timer * 0.05f);
         shell.setScale(CORE_SCALE, CORE_SCALE);
         shell.setRotation(side * timer * 1.2f);
         target.draw(shell);
       }
   }

   private:
   static constexpr float MIDDLE = 393; // polowa wysokosci miedzy sufitem a podloga
   static constexpr float CORE = 84;
   static constexpr float REACH = 142, SPIN_REACH = 262;
   static const int SPIN_START = 65, LANES_START = 75;
   static const int CHANGE_TIME = 120;

   Vector2f muzzle() const override { return {x, y}; }
   int beams() const override { return move == Sweep ? 2 : 1; }
   int motors() const { return act < 2 ? 5 : 3; }
   bool flying() const { return move == Lanes && timer > LANES_START; }

   float direction(int i) const { return spin + i * 360.f / motors(); } // stopnie
   Vector2f motorAt(int i, float distance) const
   {
     return {x + cos(direction(i) * DEGTORAD) * distance, y + sin(direction(i) * DEGTORAD) * distance};
   }

   void turnMotors()
   {
     float goal = REACH, limit = 0.5f + act * 0.35f;
     if (move == Spin && timer > SPIN_START && timer < SPIN_START + 105)
     {
       goal = SPIN_REACH;
       limit = 4.2f;
     }
     if (move == Spiral)
       limit = 1.25f;
     if (move == Lanes || move == Falling)
       goal = W;
     spinSpeed += (limit - spinSpeed) * 0.04f;
     spin += spinSpeed * turn;
     reach += (goal - reach) * (goal > SPIN_REACH ? 0.04f : 0.07f);
   }

   Move chooseAttack(float playerX, float playerY, int helpers)
   {
     const vector<Move> pools[ACTS] = {{Spiral, Beam, Call}, {Spin, Lanes, Spiral, Beam}, {Sweep, Ring, Lanes, Spiral, Call}};
     pickAttack(pools[act], helpers);
     turn = rand() % 2 ? 1 : -1;
     const float toPlayer = atan2(playerX - x, playerY - y);
     if (last == Beam)
       aim = toPlayer;
     if (last == Sweep) // oba snopy zaczynaja z boku gracza
     {
       aim = toPlayer + HALF_TURN / 2;
       sweepSide = rand() % 2 ? 1 : -1;
     }
     if (last == Lanes)
       chooseLanes(playerX, playerY);
     return last;
   }

   // Trzy z pieciu pasow, w tym zawsze ten z graczem
   void chooseLanes(float playerX, float playerY)
   {
     const float height = (GROUND - CEILING) / 5;
     vector<int> rows = {0, 1, 2, 3, 4};
     int mine = max(0, min(4, int((playerY - CEILING) / height)));
     swap(rows[0], rows[mine]);
     swap(rows[1], rows[1 + rand() % 4]);
     swap(rows[2], rows[2 + rand() % 3]);
     for (int i = 0; i < 3; i++)
       lanes[i] = CEILING + (rows[i] + 0.5f) * height;
     laneSide = playerX > W / 2 ? 1 : -1; // z dalszego brzegu
     laneX = laneSide > 0 ? -160 : W + 160;
   }

   // Migajace kolo, w ktorym zaraz zawiruja silniki
   void drawDanger(RenderTarget &target) const
   {
     const float r = SPIN_REACH + 80;
     CircleShape zone(r, 90);
     zone.setOrigin(r, r);
     zone.setPosition(x, y);
     zone.setFillColor(Color(RED.r, RED.g, RED.b, timer / 6 % 2 ? 120 : 50));
     zone.setOutlineThickness(4);
     zone.setOutlineColor(GOLD);
     target.draw(zone);
   }

   float spin = 0, spinSpeed = 0.5f, reach = REACH, fallSpeed = 0;
   int turn = 1;
   float lanes[3] = {}, laneX = 0;
   int laneSide = 1;
};
