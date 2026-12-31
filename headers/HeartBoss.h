#pragma once

// Finalowy boss: serce statku obcych, czyli gwiazda z pieciu silnikow. Wisi posrodku maszynowni,
// w trzecim akcie peka na nim tarcza i zostaje plonaca gwiazda betlejemska, a w czwartym gwiazda pokazuje twarz

#include "Boss.h"

using namespace std;
using namespace sf;

class HeartBoss: public Boss
{
   public:
   explicit HeartBoss(const Challenge &level) : Boss(level, level.heartBoss, W + 320, MIDDLE, 4) {}

   const char *name() const override { return "СЕРДЦЕ ЗВЕЗДЫ"; }
   Words changeWords() const override
   {
     if (act == 0)
       return {"МОТОРЫ НА ПОЛНУЮ МОЩЬ!", "Its engines are at full power!"};
     if (act == 1)
       return {"СЕРДЦЕ ГОРИТ!", "Its heart is on fire!"};
     return {"У ЗВЕЗДЫ ЕСТЬ ЛИЦО!", "The star has a face!"};
   }

   bool update(float playerX, float playerY, int helpers) override
   {
     orders.clear();
     age++;
     timer++;
     flash = max(0, flash - 1);
     if (move < Falling && move != Comet)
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
       return timer > (68 - act * 10) * level.rest && enter(chooseAttack(playerX, playerY, helpers));

     case Beam:
       return timer > level.warning + 65 && enter(Resting);

     case Sweep: // snopy krecace sie jak wskazowki zegara
       if (timer > level.warning)
         aim += sweepSide * (act == 3 ? 0.009f : 0.011f);
       return timer > level.warning + 200 && enter(Resting);

     case Spiral:
       if (timer >= 45 && timer % (act == 2 ? 10 : 12) == 0)
         for (int i = 0; i < arms(); i++)
         {
           Vector2f nose = motorAt(i, act == 3 ? CORE : reach + 70);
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

     case Comet:
       return flyAcross(playerY) && enter(Resting);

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
     if (hypot(px - x, py - y) < CORE + (act < 2 ? 0 : act == 2 ? 14 : 28) + margin)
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
     if (move == Comet && !crossed && timer > COMET_AIM && timer < COMET_START + 20)
       drawLane(target, lineY, CORE + 35);
     if (move == Beam || move == Sweep)
       drawAimed(target, art.beam);
     if ((move == Spiral || move == Ring || move == Call) && timer < 45)
       drawGlow(target, x, y, 110 + timer * 3.5f, move == Call ? Color(170, 120, 30) : Color(60, 170, 70));

     const Color tint = flash > 0 ? Color(255, 130, 110) : Color::White;
     if (flying())
       for (float lane : lanes)
       {
         drawFlame(target, art.fire, laneX, lane, laneSide > 0 ? 0 : 180, 1.7f);
         drawMotor(target, art.motorHot, laneX, lane, laneSide > 0 ? 0 : 180, 1, tint);
       }

     const bool cracking = move == Changing && act == 1;
     if (act < 2 && !cracking)
     {
       const bool hot = look() == 1;
       if (hot) // kliny miedzy silnikami
         art.spikes.drawMiddle(target, x, y, 0.42f, spin + tilt);
       drawHeart(target, hot ? art.coreHot : art.core, hot ? art.motorHot : art.motor, x, y, spin + tilt, reach, motors(), 1, tint);
       drawGlow(target, x, y, 34 + 6 * sin(age * 0.12f), Color(230, 60, 30));
       return;
     }

     // Tarcza odpada, a w srodku plonie gwiazda
     drawGlow(target, x, y, 210 + 25 * sin(age * 0.13f), Color(190, 95, 25));
     for (int i = 0; i < motors(); i++)
       drawMotor(target, art.motorHot, motorAt(i, reach).x, motorAt(i, reach).y, direction(i), 1, tint);
     if (look() == 3)
       drawFace(target, art, tint);
     else
     {
       art.corona.drawMiddle(target, x, y, 0.44f + 0.02f * sin(age * 0.3f), age * 1.1f);
       art.star.drawMiddle(target, x, y, 0.95f, -age * 1.2f + tilt);
     }
     drawGlow(target, x, y, 80, flash > 0 ? Color(200, 60, 40) : Color(110, 70, 20));
     if (cracking)
       for (int side : {-1, 1}) // dwie polowki tarczy
       {
         const int half = art.coreHot.width() / 2;
         Sprite shell(art.coreHot.texture, IntRect(side < 0 ? 0 : half, 0, half, art.coreHot.height()));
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
   static const int SPIN_START = 65, LANES_START = 75, COMET_AIM = 45, COMET_START = 100;
   static const int CHANGE_TIME = 120;

   Vector2f muzzle() const override { return {x, y}; }
   int beams() const override { return move != Sweep ? 1 : act == 3 ? 3 : 2; }
   int motors() const { return act < 2 ? 5 : act == 2 ? 3 : 0; }
   int arms() const { return motors() ? motors() : 5; } // bez silnikow strzela sama gwiazda
   bool flying() const { return move == Lanes && timer > LANES_START; }

   float direction(int i) const { return spin + i * 360.f / arms(); } // stopnie
   Vector2f motorAt(int i, float distance) const
   {
     return {x + cos(direction(i) * DEGTORAD) * distance, y + sin(direction(i) * DEGTORAD) * distance};
   }

   void turnMotors()
   {
     float goal = REACH, limit = 0.5f + min(act, 2) * 0.35f;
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
     const vector<Move> pools[] = {{Spiral, Beam, Call}, {Spin, Lanes, Spiral, Beam}, {Sweep, Ring, Lanes, Spiral, Call}, {Comet, Sweep, Ring, Spiral}};
     pickAttack(pools[act], helpers);
     turn = rand() % 2 ? 1 : -1;
     const float toPlayer = atan2(playerX - x, playerY - y);
     if (last == Beam)
       aim = toPlayer;
     if (last == Sweep) // gracz zaczyna w polowie drogi miedzy snopami
     {
       aim = toPlayer + (act == 3 ? HALF_TURN / 3 : HALF_TURN / 2);
       sweepSide = rand() % 2 ? 1 : -1;
     }
     if (last == Lanes)
       chooseLanes(playerX, playerY);
     if (last == Comet)
     {
       laneSide = playerX > W / 2 ? 1 : -1; // odlatuje na dalszy brzeg
       crossed = false;
     }
     return last;
   }

   // Cofa sie do brzegu, przelatuje przez cala plansze i wraca z drugiej strony; true, gdy znow jest na miejscu
   bool flyAcross(float playerY)
   {
     if (crossed)
     {
       x += max(-8.f, min(8.f, (W / 2 - x) * 0.045f));
       y += (MIDDLE - y) * 0.03f;
       return fabs(x - W / 2) < 30;
     }
     if (timer <= COMET_AIM)
       lineY = max(CEILING + CORE + 25, min(GROUND - CORE - 25, playerY));
     y += (lineY - y) * 0.09f;
     if (timer < COMET_START)
       x += max(-13.f, min(13.f, ((laneSide > 0 ? 110 : W - 110) - x) * 0.07f));
     else
       x += laneSide * min(17.f, (timer - COMET_START) * 0.6f);
     if (x > -300 && x < W + 300)
       return false;
     x = laneSide > 0 ? -300 : W + 300;
     crossed = true;
     return false;
   }

   // Ostatni akt: twarz maski na postrzepionym wybuchu, za nia plomienie albo warkocz komety
   void drawFace(RenderTarget &target, const BoardArt &art, Color tint) const
   {
     if (move == Comet && !crossed && timer > COMET_START)
     {
       Sprite tail(art.comet.texture);
       tail.setOrigin(150, art.comet.height() / 2);
       tail.setPosition(x, y);
       tail.setScale(-laneSide * (0.8f + 0.04f * sin(age * 0.6f)), 0.7f);
       target.draw(tail);
     }
     art.corona.drawMiddle(target, x, y, 0.5f + 0.02f * sin(age * 0.3f), age * 1.4f);
     art.halo.drawMiddle(target, x, y, 0.38f, -age * 0.9f);
     Sprite face(art.starFace.texture);
     face.setOrigin(art.starFace.width() / 2, art.starFace.height() / 2);
     face.setPosition(x, y);
     face.setScale(0.33f, 0.33f + 0.02f * sin(age * 0.25f));
     face.setRotation(tilt + sin(age * 0.06f) * 7);
     face.setColor(tint);
     target.draw(face);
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
   float lineY = 0;      // wysokosc przelotu komety
   bool crossed = false; // przeleciala i wraca na srodek
};
