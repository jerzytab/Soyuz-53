#pragma once

// Rakieta z salwy «Катюши»: sama skreca do celu, ktory wskazuje jej gra

#include "Main.h"
#include "Asteroid.h"
#include <math.h>

using namespace std;
using namespace sf;

class rocket: public Entity
{
   public:
   rocket(const Texture &texture, float x, float y, float direction) // direction w stopniach
   {
     name="rocket";
     Animation picture(texture, 46);
     settings(picture, 0, 0, direction, 14);
     this->x = x;
     this->y = y;
   }

   // Im starsza, tym ciasniej skreca, wiec nie krazy bez konca wokol celu
   void steer(float toX, float toY)
   {
     if (age < 8) // najpierw rozlatuja sie na boki
       return;
     float turn = remainder(atan2(toY - y, toX - x) / DEGTORAD - angle, 360.f), limit = 5 + age * 0.15f;
     angle += max(-limit, min(limit, turn));
   }

   void update()
   {
     age++;
     float speed = min(11.f, 5 + age * 0.25f);
     dx = cos(angle * DEGTORAD) * speed;
     dy = sin(angle * DEGTORAD) * speed;
     x += dx;
     y += dy;
     if (age > 130) life=0;
   }

   private:
   int age = 0;
};
