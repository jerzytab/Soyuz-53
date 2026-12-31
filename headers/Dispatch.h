#pragma once

// Komunikaty z centrum lotow (ЦУП) u dolu planszy

#include "Soviet.h"
#include "Sounds.h"
#include <string>

using namespace std;
using namespace sf;

class Dispatch
{
   public:
   explicit Dispatch(Sounds &s) : sounds(s) {}

   // Ostrzezenie przerywa wszystko, pochwala czeka na wolne lacze i inaczej przepada
   void send(const string &russian, const string &english, bool warning = false)
   {
     if (active() && !warning)
       return;
     text = utf8(russian);
     subtitle = english;
     isWarning = warning;
     started = true;
     clock.restart();
     sounds.radio.play();
   }

   void draw(RenderTarget &target, const Font &font) const
   {
     if (!active())
       return;
     float t = clock.getElapsedTime().asSeconds();
     float y = H - 64 * min(easeOut(t / 0.3f), easeOut((DURATION - t) / 0.3f));

     drawPolygon(target, {{0, y}, {600, y}, {574, y + 64}, {0, y + 64}}, isWarning ? RED : NAVY);
     drawPolygon(target, {{0, y - 4}, {602, y - 4}, {600, y}, {0, y}}, GOLD);
     drawLabel(target, font, "ЦУП", 28, 20, y + 13, GOLD);
     drawText(target, font, text.substring(0, max(0.f, t - 0.3f) * 40), 24, 105, y + 5, CREAM);
     drawLabel(target, font, subtitle, 15, 105, y + 38, SAND);
   }

   private:
   static constexpr float DURATION = 3.5f;

   bool active() const { return started && clock.getElapsedTime().asSeconds() < DURATION; }

   Sounds &sounds;
   String text;
   string subtitle;
   bool isWarning = false, started = false;
   Clock clock;
};
