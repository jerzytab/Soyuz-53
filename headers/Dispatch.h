#pragma once

// Komunikaty z centrum lotow (ЦУП) u dolu planszy

#include "Poster.h"
#include "Sounds.h"
#include <string>

using namespace std;
using namespace sf;

class Dispatch
{
   public:
   Dispatch(Sounds &s, const float &now) : sounds(s), clock(now) {}

   // Ostrzezenie i pilna wiadomosc przerywaja wszystko, pochwala czeka na wolne lacze i inaczej przepada
   void send(const string &russian, const string &english, bool warning = false, bool urgent = false)
   {
     if (active() && !warning && !urgent)
       return;
     text = utf8(russian);
     subtitle = english;
     isWarning = warning;
     started = true;
     clock.restart();
     sounds.radio.play();
   }

   void draw(RenderTarget &target, const Font &font, const Poster &crew, const Poster &pilots) const
   {
     if (!active())
       return;
     float t = clock.seconds();
     float out = 1 - min(easeOut(t / 0.3f), easeOut((DURATION - t) / 0.3f));
     float y = H - 78 + 240 * out;

     // Zdjecie zalogi w papierowej ramce, lekko przekrzywione
     Transform tilt;
     tilt.rotate(-4, 95, y - 50);
     auto frame = [&](float edge, Color color)
     {
       drawPolygon(target, {tilt.transformPoint(20 - edge, y - 122 - edge), tilt.transformPoint(176 + edge, y - 122 - edge),
                            tilt.transformPoint(176 + edge, y + 10 + edge), tilt.transformPoint(20 - edge, y + 10 + edge)}, color);
     };
     frame(9, INK);
     frame(6, CREAM);
     frame(0, isWarning ? RED : GOLD);
     // Przy ostrzezeniach powazny lotnik zamiast usmiechnietej zalogi
     IntRect cut = isWarning ? IntRect(584, 0, 234, 198) : IntRect(330, 0, 714, 604);
     Sprite photo(isWarning ? pilots.texture : crew.texture, cut);
     photo.setScale(156.f / cut.width, 156.f / cut.width);
     photo.setPosition(20, y - 122);
     target.draw(photo, tilt);

     drawPolygon(target, {{0, y - 4}, {690, y - 12}, {660, y + 330}, {0, y + 330}}, INK);
     drawPolygon(target, {{0, y + 2}, {682, y - 6}, {652, y + 330}, {0, y + 330}}, CREAM);
     drawPolygon(target, {{0, y + 2}, {136, y}, {112, y + 330}, {0, y + 330}}, RED);
     drawLabel(target, font, "ЦУП", 34, 26, y + 18, CREAM);
     drawText(target, font, text.substring(0, max(0.f, t - 0.3f) * 40), 27, 150, y + 7, isWarning ? RED : INK);
     drawLabel(target, font, subtitle, 16, 150, y + 45, DARK_RED);
   }

   private:
   static constexpr float DURATION = 3.5f;

   bool active() const { return started && clock.seconds() < DURATION; }

   Sounds &sounds;
   String text;
   string subtitle;
   bool isWarning = false, started = false;
   Stopwatch clock;
};
