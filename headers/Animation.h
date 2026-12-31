#pragma once

#include "SFML/Graphics.hpp"

using namespace std;
using namespace sf;

class Animation
{
   public:
   Sprite sprite;

   Animation(){}

   // size: dluzszy bok na planszy w pikselach. Srodek obrazka jest srodkiem obiektu, tak jak w kolizjach
   Animation(const Texture &t, float size)
   {
     sprite.setTexture(t);
     sprite.setOrigin(t.getSize().x/2.f, t.getSize().y/2.f);
     float scale = size / max(t.getSize().x, t.getSize().y);
     sprite.setScale(scale, scale);
   }

};
