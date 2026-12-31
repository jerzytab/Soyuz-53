#pragma once

#include "SFML/Graphics.hpp"
#include "Main.h"
#include <iostream>
#include <time.h>
#include <list>
#include <math.h>
#include "Animation.h"

using namespace std;
using namespace sf;

class Entity
{
   public:
   float x,y,dx,dy,R,angle;
   bool life;
   float wounds = 0; // slabe trafienia zbieraja sie, az razem dadza cale
   std::string name;
   Animation anim;

   Entity()
   {
     life=1; dx=0; dy=0;
   }

    void settings(Animation &a,int X,int Y,float Angle=0,int radius=1)
   {
     anim = a;
     x=X; y=Y;
     angle = Angle;
     R = radius;
   }

   virtual void update(){};

   // Boki planszy sie lacza. Gora i dol tez, chyba ze jest grunt: wtedy obiekt sie odbija
   void wrap(float bounce)
   {
     if (x>W) x=0; if (x<0) x=W;
     if (GROUND==0)
      { if (y>H) y=0; if (y<0) y=H; }
     else if (y>GROUND-R)
      { y=GROUND-R; dy=-fabs(dy)*bounce; }
     else if (y<CEILING+R)
      { y=CEILING+R; dy=fabs(dy)*bounce; }
   }

   void draw(RenderWindow &app)
   {
     anim.sprite.setPosition(x,y);
     anim.sprite.setRotation(angle+90);
     app.draw(anim.sprite);

     CircleShape circle(R);
     circle.setFillColor(Color(255,0,0,170));
     circle.setPosition(x,y);
     circle.setOrigin(R,R);
     //app.draw(circle);
   }

   virtual ~Entity(){};
};


class asteroid: public Entity
{
   public:
   float spin; // obrot w stopniach na klatke

   asteroid()
   {
     dx=rand()%8-4;
     dy=rand()%8-4;
     spin=(rand()%31-15)/10.f;
     name="asteroid";
   }

   void update()
   {
     x+=dx;
     y+=dy;
     angle+=spin;

     wrap(1);
   }

};
