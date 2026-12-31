#pragma once

#include "SFML/Graphics.hpp"
#include "Main.h"
#include <iostream>
#include "Asteroid.h"
#include <time.h>
#include <list>
#include <math.h>
#include <vector>

using namespace std;
using namespace sf;

class player: public Entity
{
   public:
   bool thrust = false;
   vector<Vector3f> trail; // x, y i kat z ostatnich klatek uniku

   player()
   {
     name="player";
   }

   // Zryw w podana strone (stopnie); rozped sprzed uniku zostaje
   void dash(float direction)
   {
     dashFrames = DASH_FRAMES;
     dashX = cos(direction*DEGTORAD)*DASH_SPEED;
     dashY = sin(direction*DEGTORAD)*DASH_SPEED;
   }

   void update()
   {
     if (dashFrames>0)
      { dashFrames--;
        trail.push_back(Vector3f(x,y,angle));
        x+=dashX;
        y+=dashY; }
     else if (!trail.empty())
        trail.erase(trail.begin());

     if (thrust)
      { dx+=cos(angle*DEGTORAD)*0.2;
        dy+=sin(angle*DEGTORAD)*0.2; }
     else
      { dx*=0.99;
        dy*=0.99; }

    int maxSpeed=15;
    float speed = sqrt(dx*dx+dy*dy);
    if (speed>maxSpeed)
     { dx *= maxSpeed/speed;
       dy *= maxSpeed/speed; }

    x+=dx;
    y+=dy;

    if (GROUND>0) dy+=GRAVITY;
    wrap(0.4f);
   }

   private:
   static const int DASH_FRAMES = 11;
   static constexpr float DASH_SPEED = 20;
   static constexpr float GRAVITY = 0.012f; // slabe przyciaganie Ksiezyca
   int dashFrames = 0;
   float dashX = 0, dashY = 0;

};
