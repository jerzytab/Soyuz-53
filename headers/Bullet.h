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
   float speed = 9;          // piksele na klatke
   int left = 0;             // klatki do konca zasiegu; 0 - az do brzegu planszy
   int look = 0;             // wyglad: numer dowodcy
   float size = 1;
   int age = 0;
   bool faded = false;       // doleciala do konca zasiegu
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
     dx=cos(angle*DEGTORAD)*speed;
     dy=sin(angle*DEGTORAD)*speed;
     age++;
     if (left>0 && --left==0) { life=0; faded=true; }
     x+=dx;
     y+=dy;

     if (x>W || x<0 || y>H || y<0 || (GROUND>0 && (y>GROUND || y<CEILING))) life=0;
   }

};
