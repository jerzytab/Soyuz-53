#pragma once

// Boss Ksiezyca: carowie na trojglowym wielbladzie i gwiazda, ktora ich prowadzi.
// Chodzi po gruncie, w drugim akcie plonie i galopuje, a w ostatnim unosi go gwiazda

#include "Boss.h"

using namespace std;
using namespace sf;

class MoonBoss: public Boss
{
   public:
   explicit MoonBoss(const Challenge &level) : Boss(level, level.moonBoss, W + 230, GROUND - HALF), starX(W + 100), starY(150) {}

   const char *name() const override { return "ЛУННЫЙ ЦАРЬ"; }
   Words changeWords() const override
   {
     if (act == 0)
       return {"ОН ПОШЁЛ В ГАЛОП!", "It is galloping! Fly high!"};
     return {"ЗВЕЗДА ПОДНЯЛА ЕГО!", "The star has lifted it up!"};
   }

   bool update(float playerX, float playerY, int helpers) override
   {
     orders.clear();
     slams = false;
     age++;
     timer++;
     flash = max(0, flash - 1);
     tilt *= 0.9f;
     if (move != Stomp && move < Falling) // w trzecim akcie wisi w powietrzu, chyba ze atakuje z gruntu
       lift += ((act == 2 && move != Charge && move != Changing ? 150 + sin(age * 0.03f) * 45 : 0) - lift) * 0.05f;
     followStar();
     bool changed = perform(playerX, playerY, helpers);
     y = GROUND - HALF - lift;
     return changed;
   }

   // Tulow i szyja z glowami
   bool touches(float px, float py, float margin) const override
   {
     auto inside = [&](float mx, float my, float a, float b)
     {
       float dx = (px - mx) / (a + margin), dy = (py - my) / (b + margin);
       return dx * dx + dy * dy < 1;
     };
     return alive() && (inside(x - facing * 30, y, 105, 150) || inside(x + facing * 105, y - 40, 58, 50));
   }

   void draw(RenderTarget &target, const BoardArt &art) const override
   {
     if (move == Charge && timer > 30 && timer < CHARGE_START + 25)
       drawLane(target, GROUND - HALF, HALF + 6);
     if (move == Stomp && timer < STOMP_LAND) // tu wyladuje
       drawSpot(target, landX, Color(RED.r, RED.g, RED.b, timer / 6 % 2 ? 170 : 80), 150);
     if (move < Falling)
       drawSpot(target, x, Color(0, 0, 0, 90), 140 - lift * 0.2f);
     if (move == Beam || move == Sweep)
       drawAimed(target, art.beam);
     if ((move == Volley && timer < 35) || (move == Call && timer < 40))
       drawGlow(target, mouth().x, mouth().y, 40 + timer * 2.5f, move == Call ? Color(170, 120, 30) : Color(60, 170, 70));
     if ((move == Ring || move == Rocks) && timer < 45)
       drawGlow(target, starX, starY, 60 + timer * 3.f, Color(60, 170, 70));

     // Kiwa sie na nogach jak wycinanka na patyku; obrot wokol kopyt
     const bool walking = lift < 6 && fabs(speed) > 0.3f;
     const Poster &picture = look() == 0 ? art.king : look() == 1 ? art.kingFire : art.kingNight;
     Sprite body(picture.texture);
     const float scale = 2 * HALF / art.king.height();
     body.setOrigin(picture.width() / 2, picture.height());
     body.setPosition(x, y + HALF + 4 - (walking ? fabs(sin(age * 0.16f)) * 7 : 0));
     body.setScale(-facing * scale, scale * (move == Stomp && timer < STOMP_JUMP ? 1 - 0.14f * min(1.f, timer / 30.f) : 1));
     body.setRotation(tilt + (walking ? sin(age * 0.16f) * 3 : 0));
     body.setColor(flash > 0 ? Color(255, 130, 110) : Color::White);
     target.draw(body);

     if (move >= Falling)
       return;
     drawGlow(target, starX, starY, 95 + 12 * sin(age * 0.1f), Color(150, 115, 40));
     if (act == 2) // gwiazda trzyma go na promieniu
       drawPolygon(target, {{starX - 5, starY}, {starX + 5, starY}, {x + 70, y - 90}, {x - 70, y - 90}}, Color(CREAM.r, CREAM.g, CREAM.b, 60));
     if (look() == 2)
       art.halo.drawMiddle(target, starX, starY, 0.3f + 0.02f * sin(age * 0.2f), -age * 0.8f);
     art.star.drawMiddle(target, starX, starY, look() == 2 ? 0.62f : 0.5f, age * 1.5f);
   }

   private:
   static constexpr float HALF = 165; // polowa wysokosci
   static constexpr float OUTSIDE = 230;
   static const int CHARGE_START = 110;
   static const int STOMP_JUMP = 45, STOMP_LAND = 115;
   static const int CHANGE_TIME = 120;

   Vector2f muzzle() const override { return {starX, starY}; }
   Vector2f gun() const override { return mouth(); }
   Vector2f mouth() const { return {x + facing * 145, y - 50}; }

   bool perform(float playerX, float playerY, int helpers)
   {
     switch (move)
     {
     case Arriving:
       walk(W * 0.72f, 2.6f);
       return timer > 150 && enter(Resting);

     case Resting:
       walk(playerX, 1.5f + act * 0.5f);
       return timer > (85 - act * 12) * level.rest && enter(chooseAttack(playerX, playerY, helpers));

     case Volley: // kazda glowa pluje po kolei
       walk(playerX, 0.6f);
       if (timer == 35 || timer == 60 || timer == 85)
         fan(Order::Bolt, mouth() + Vector2f(0, (timer - 60) * 1.4f), playerX, playerY, 2 + act + level.moreBolts / 2, 0.24f, 4.2f);
       return timer > 105 && enter(Resting);

     case Stomp:
       stomp(playerX);
       return timer > STOMP_LAND + 30 && enter(Resting);

     case Call:
       speed = 0;
       if (timer == 40)
         orders.push_back({Order::Knight, x + facing * 120, GROUND - 60, 0, 0});
       return timer > 70 && enter(Resting);

     case Beam:
       speed = 0;
       return timer > level.warning + 70 && enter(Resting);

     case Sweep:
       speed = 0;
       turnSweep();
       return timer > level.warning + SWEEP_TIME && enter(Resting);

     case Ring:
       speed = 0;
       if (timer == 50 || timer == 90 || timer == 130)
         ring({starX, starY}, 13, timer / 40 * 0.5f);
       return timer > 150 && enter(Resting);

     case Rocks: // deszcz meteorow
       walk(playerX, 0.8f);
       if (timer >= 45 && timer % 14 == 0)
         orders.push_back({Order::Rock, 60.f + rand() % int(W - 120), -30, 1.5708f + (rand() % 60 - 30) / 100.f, 4});
       return timer > 110 && enter(Resting);

     case Charge:
       return gallop();

     case Changing:
       speed = 0;
       tilt = sin(age * 0.9f) * 6;
       x += (max(170.f, min(W - 170, x)) - x) * 0.05f;
       if (timer < CHANGE_TIME)
         return false;
       act++;
       return enter(Resting);

     case Falling: // przewraca sie i zapada w pyl
       lift += (0 - lift) * 0.12f;
       tilt = facing * min(78.f, timer * timer * 0.03f);
       if (timer == 51)
         slams = true;
       if (timer > 90)
         lift = -(timer - 90) * 2.6f;
       return timer > 200 && enter(Gone);

     default: return false;
     }
   }

   Move chooseAttack(float playerX, float playerY, int helpers)
   {
     const vector<Move> pools[] = {{Volley, Stomp, Call}, {Charge, Beam, Stomp, Volley}, {Ring, Sweep, Rocks, Stomp}};
     pickAttack(pools[act], helpers);
     if (last == Beam)
       aimBeam(playerX, playerY);
     if (last == Sweep)
       aimSweep(playerX);
     if (last == Charge)
       chargeSide = playerX > W / 2 ? 1 : -1;
     return last;
   }

   void walk(float toX, float limit)
   {
     float goal = max(150.f, min(W - 150, toX));
     speed += (max(-limit, min(limit, (goal - x) * 0.03f)) - speed) * 0.08f;
     x += speed;
     if (fabs(toX - x) > 60) // nad glowa gracza nie obraca sie co chwile
       facing = toX > x ? 1 : -1;
   }

   void followStar()
   {
     bool alone = move == Sweep || move == Ring; // na te ataki wylatuje na srodek
     float goalX = alone ? W / 2 : x + facing * 60, goalY = alone ? 150 : max(105.f, y - 235);
     if ((move == Beam || move == Sweep) && timer > 25) // stoi, gdy swieci
       return;
     starX += (goalX - starX) * 0.07f;
     starY += (goalY - starY) * 0.07f;
   }

   void stomp(float playerX)
   {
     speed = 0;
     if (timer == 1)
     {
       landX = max(170.f, min(W - 170, playerX));
       fromX = x;
       fromLift = lift;
     }
     if (timer < STOMP_JUMP)
       return;
     float t = min(1.f, float(timer - STOMP_JUMP) / (STOMP_LAND - STOMP_JUMP));
     x = fromX + (landX - fromX) * t;
     lift = fromLift * (1 - t) + 230 * 4 * t * (1 - t);
     tilt = facing * (t - 0.5f) * -16;
     if (timer != STOMP_LAND)
       return;
     slams = true;
     for (int side : {-1, 1})
       for (float push : {4.f, 6.f})
         orders.push_back({Order::Bolt, x + side * 130, GROUND - 16, side > 0 ? 0 : 3.1415927f, push});
     for (int i = 0; i < 4 + act; i++) // odlamki w gore
       orders.push_back({Order::Bolt, x, GROUND - 40, -1.5708f + (i - (3 + act) / 2.f) * 0.42f, 4.2f});
   }

   // Najpierw cofa sie do brzegu, potem biegnie przez cala plansze; ucieczka tylko gora
   bool gallop()
   {
     if (timer < CHARGE_START)
     {
       speed = max(-12.f, min(12.f, ((chargeSide > 0 ? 40 : W - 40) - x) * 0.07f));
       x += speed;
       if (timer > 50)
         tilt = -chargeSide * 5 + sin(age * 0.8f) * 2;
     }
     else
     {
       speed = chargeSide * min(15.f, (timer - CHARGE_START) * 0.5f);
       x += speed;
       tilt = chargeSide * 7;
     }
     facing = chargeSide;
     if (timer < CHARGE_START || (x > -OUTSIDE && x < W + OUTSIDE))
       return false;
     speed = 0;
     return enter(Resting);
   }

   // Owal na gruncie: cien albo znak ladowania
   void drawSpot(RenderTarget &target, float middle, Color color, float half) const
   {
     CircleShape spot(half, 40);
     spot.setOrigin(half, half);
     spot.setPosition(middle, GROUND);
     spot.setScale(1, 0.13f);
     spot.setFillColor(color);
     target.draw(spot);
   }

   float starX, starY;
   float lift = 0, speed = 0; // wysokosc kopyt nad gruntem i chod w bok
   float landX = 0, fromX = 0, fromLift = 0;
   int facing = -1, chargeSide = 1;
};
