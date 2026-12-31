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
   float power = 0.2f, maxSpeed = 15; // ciag silnika i najwieksza predkosc
   int bumped = 0;         // w tej klatce uderzyl w grunt (1) albo w sufit (-1)
   bool ghosts = false;    // smuga zostaje tez bez uniku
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
     if (dashFrames>0 || ghosts)
        trail.push_back(Vector3f(x,y,angle));
     if (dashFrames>0)
      { dashFrames--;
        x+=dashX;
        y+=dashY; }
     if (trail.size()>12 || (!trail.empty() && dashFrames==0 && !ghosts))
        trail.erase(trail.begin());

     if (thrust)
      { dx+=cos(angle*DEGTORAD)*power;
        dy+=sin(angle*DEGTORAD)*power; }
     else
      { dx*=0.99;
        dy*=0.99; }

    float speed = sqrt(dx*dx+dy*dy);
    if (speed>maxSpeed)
     { dx *= maxSpeed/speed;
       dy *= maxSpeed/speed; }

    x+=dx;
    y+=dy;

    dy+=GRAVITY;
    bumped = GROUND==0 ? 0 : y>GROUND-R ? 1 : y<CEILING+R ? -1 : 0;
    wrap(0.4f);
    if (bumped) // odskakuje tak, zeby nie szorowac po scianie
       dy = -bumped*max(BOUNCE, (float)fabs(dy));
   }

   private:
   static const int DASH_FRAMES = 11;
   static constexpr float BOUNCE = 2.2f;
   static constexpr float DASH_SPEED = 20;
   int dashFrames = 0;
   float dashX = 0, dashY = 0;

};
