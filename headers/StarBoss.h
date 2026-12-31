#pragma once

// Statek obcych na koncu gry: trzy akty, kazdy z wlasnymi atakami i zapowiedzia przed ciosem

#include "Boss.h"

using namespace std;
using namespace sf;

class StarBoss: public Boss
{
   public:
   explicit StarBoss(const Challenge &level) : Boss(level, level.starBoss, W / 2, -140) {}

   const char *name() const override { return "ПРИШЕЛЬЦЫ"; }
   Words changeWords() const override
   {
     if (act == 0)
       return {"ОН ИДЁТ НА ТАРАН!", "He is going to ram us!"};
     return {"ОН ПОКАЗАЛ ЛИЦО!", "It has shown its face!"};
   }

   bool update(float playerX, float playerY, int helpers) override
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
       return timer > (85 - act * 15) * level.rest && enter(chooseAttack(playerX, playerY, helpers));

     case Beam:
       hover(playerX, playerY, 0.7f);
       return timer > level.warning + 75 && enter(Resting);

     case Sweep:
       hover(W / 2, playerY, 1);
       turnSweep();
       return timer > level.warning + SWEEP_TIME && enter(Resting);

     case Rocks:
       hover(playerX, playerY, 1.5f);
       if (timer == 35)
         fan(Order::Rock, {x, y}, playerX, playerY, 2 + act, 0.5f, 4);
       return timer > 60 && enter(Resting);

     case Volley:
       hover(playerX, playerY, 1.5f);
       if (timer == 40 || timer == 70 || timer == 100)
         fan(Order::Bolt, {x, y}, playerX, playerY, (act > 0 ? 5 : 3) + level.moreBolts, 0.24f, 4.6f);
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
         ring({x, y}, 14, timer / 40 * 0.5f);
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

   // Elipsa talerza powiekszona o margin; w trzecim akcie takze maska nad nim
   bool touches(float px, float py, float margin) const override
   {
     auto inside = [&](float middle, float a, float b)
     {
       float dx = (px - x) / (a + margin), dy = (py - middle) / (b + margin);
       return dx * dx + dy * dy < 1;
     };
     return alive() && (inside(y, act == 0 ? 138 : 158, 52) || (act == 2 && inside(y - 80, 58, 95)));
   }

   void draw(RenderTarget &target, const BoardArt &art) const override
   {
     const Poster &saucer = art.saucer, &mask = art.mask;
     if (move == Charge && timer > CHARGE_AIM && timer < CHARGE_START + 25)
       drawLane(target, lineY, 58);
     if (move == Beam || move == Sweep)
       drawAimed(target, art.beam);
     if ((move == Volley || move == Ring || move == Call || move == Rocks) && timer < 45) // zbiera sily
       drawGlow(target, x, y, 60 + timer * 3.5f, move == Call ? Color(170, 120, 30) : Color(60, 170, 70));

     const Color tint = flash > 0 ? Color(255, 130, 110) : Color::White;
     const bool unmasking = move == Changing && act == 1;
     if (look() == 0)
     {
       drawSaucer(target, saucer, x, y, SCALE, tilt, age / 60.f, tint);
       return;
     }
     if (act < 2 && !unmasking) // rozpalony taran z klinami na brzegu
     {
       drawPart(target, art.saucerRam, IntRect(0, 0, art.saucerRam.width(), art.saucerRam.height()), x, y, tilt, tint);
       drawGlow(target, x, y + 14, 130 + 14 * sin(age * 0.2f), Color(90, 26, 12));
       return;
     }

     // Trzeci akt: kopula odpadla, a spod niej wyszla maska
     float out = unmasking ? min(1.f, timer / 70.f) : 1;
     art.halo.drawMiddle(target, x, y - 95 * out, 0.52f * out, age * 0.6f);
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
     drawPart(target, art.saucerBurnt, IntRect(0, 0, art.saucerBurnt.width(), art.saucerBurnt.height()), x, y, tilt, tint);
     if (unmasking)
       drawPart(target, art.saucerRam, IntRect(0, 0, art.saucerRam.width(), DOME), x + timer * 2.5f, y - timer * 5.f, tilt + timer * 5, tint);
   }

   private:
   static constexpr float SCALE = 0.42f;
   static const int DOME = 350; // tyle pikseli od gory obrazka tarana zajmuje kopula
   static const int CHARGE_AIM = 45, CHARGE_START = 105; // koniec celowania i poczatek szarzy
   static constexpr float OUTSIDE = 175;
   static const int CHANGE_TIME = 120;

   Vector2f muzzle() const override { return {x, y + 30}; }

   // Trzyma sie nad gola; limit to najwieksza predkosc w bok
   void hover(float overX, float playerY, float limit)
   {
     float goalX = min(W - 170, max(170.f, overX)), goalY = min(330.f, max(act == 2 ? 235.f : 150.f, playerY - 330));
     speedX += (max(-limit, min(limit, (goalX - x) * 0.03f)) - speedX) * 0.06f;
     x += speedX;
     y += max(-2.f, min(2.f, (goalY - y) * 0.03f)) + sin(age * 0.05f) * 0.5f;
     tilt = speedX * 2.5f + sin(age * 0.035f) * 3;
   }

   Move chooseAttack(float playerX, float playerY, int helpers)
   {
     const vector<Move> pools[] = {{Beam, Rocks, Volley}, {Charge, Call, Volley, Beam}, {Ring, Sweep, Call, Charge}};
     pickAttack(pools[act], helpers);
     if (last == Beam)
       aimBeam(playerX, playerY);
     if (last == Sweep)
       aimSweep(playerX);
     if (last == Charge)
       chargeSide = playerX > W / 2 ? 1 : -1; // odlatuje na przeciwny brzeg
     return last;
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

   float speedX = 0, fallSpeed = 0, lineY = 0;
   int chargeSide = 1;
};
