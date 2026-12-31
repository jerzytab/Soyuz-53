#pragma once

#include "SFML/Graphics.hpp"
#include "Main.h"
#include "Asteroid.h"
#include <iostream>
#include <time.h>
#include <list>
#include <math.h>
#include <algorithm>
#include <vector>

using namespace std;
using namespace sf;

class bullet: public Entity
{
   public:
   float power = 1;          // 1 to jedno zwykle trafienie
   int range = 0;            // klatki lotu; 0 - az do brzegu planszy
   int pierces = 0;          // ilu wrogow jeszcze przebije
   vector<Entity *> struck;  // juz trafieni, zeby nie ranic ich co klatke

   bullet()
   {
     name="bullet";
   }

   // false, gdy ten wrog juz dostal tym pociskiem
   bool strike(Entity *enemy)
   {
     if (find(struck.begin(), struck.end(), enemy) != struck.end())
       return false;
     struck.push_back(enemy);
     if (pierces-- == 0) life=0;
     return true;
   }

   void  update()
   {
     dx=cos(angle*DEGTORAD)*6;
     dy=sin(angle*DEGTORAD)*6;
     // angle+=rand()%7-3;
     if (range>0 && --range==0) life=0;
     x+=dx;
     y+=dy;

     if (x>W || x<0 || y>H || y<0 || (GROUND>0 && (y>GROUND || y<CEILING))) life=0;
   }

};
