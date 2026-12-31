#pragma once

// Animacje rozgrywki: wybuchy i wstrzas ekranu. Czas liczony w klatkach (60/s), jak ruch w grze

#include "SFML/Graphics.hpp"
#include "Main.h"
#include "Soviet.h"
#include <math.h>
#include <stdlib.h>
#include <vector>

using namespace std;
using namespace sf;

const Color ROCK_LIGHT(184, 170, 152);
const Color ROCK_DARK(96, 92, 100);

struct Particle
{
    Vector2f position, speed;
    float angle, spin, size;
    int age, lifetime;
    bool star; // gwiazdka albo trojkatny odlamek
    Color color;
};

inline float randomBetween(float a, float b)
{
    return a + (b - a) * rand() / RAND_MAX;
}

class Explosions
{
   public:
   // power: 1 to duza asteroida; shard - kolor odlamkow
   void add(float x, float y, float power, Color shardLight, Color shardDark)
   {
     int shards = 16 * power, stars = 10 * power;
     for (int i = 0; i < shards + stars; i++)
     {
       Particle p;
       p.star = i >= shards;
       float direction = randomBetween(0, 360) * DEGTORAD;
       float speed = randomBetween(0.8f, p.star ? 6 : 4) * (0.6f + 0.4f * power);
       p.position = Vector2f(x, y);
       p.speed = Vector2f(cos(direction) * speed, sin(direction) * speed);
       p.angle = randomBetween(0, 360);
       p.spin = randomBetween(-12, 12);
       p.size = randomBetween(4, 11) * (0.7f + 0.3f * power);
       p.age = 0;
       p.lifetime = randomBetween(25, 55);
       if (p.star) p.color = i % 2 ? GOLD : RED;
       else p.color = i % 2 ? shardLight : shardDark;
       particles.push_back(p);
     }
   }

   void update()
   {
     for (size_t i = 0; i < particles.size();)
     {
       Particle &p = particles[i];
       p.position += p.speed;
       p.speed *= 0.97f;
       p.angle += p.spin;
       if (++p.age >= p.lifetime)
       {
         p = particles.back();
         particles.pop_back();
       }
       else
         i++;
     }
   }

   // Wszystko w jednej tablicy wierzcholkow, wiec to jedno rysowanie na klatke
   void draw(RenderTarget &target) const
   {
     VertexArray shapes(Triangles);
     for (const Particle &p : particles)
     {
       float left = 1 - float(p.age) / p.lifetime;
       Color color = p.color;
       color.a = 255 * min(1.f, left * 2);
       float size = p.size * (0.4f + 0.6f * left);
       int corners = p.star ? 10 : 3;
       auto corner = [&](int i)
       {
         float a = (p.angle + i * 360.f / corners) * DEGTORAD;
         float r = p.star && i % 2 ? size * 0.382f : size;
         return Vertex(p.position + Vector2f(cos(a) * r, sin(a) * r), color);
       };
       for (int i = 0; i < corners; i++)
       {
         shapes.append(Vertex(p.position, color));
         shapes.append(corner(i));
         shapes.append(corner(i + 1));
       }
     }
     target.draw(shapes);
   }

   private:
   vector<Particle> particles;
};

class ScreenShake
{
   public:
   // Najwyzej MAX_SHAKE, bo o tyle tlo wystaje poza plansze
   void hit(float power) { strength = min(MAX_SHAKE, max(strength, power)); }

   void update()
   {
     strength *= 0.9f;
     if (strength < 0.3f) strength = 0;
   }

   View apply(View view) const
   {
     view.move(randomBetween(-strength, strength), randomBetween(-strength, strength));
     return view;
   }

   static constexpr float MAX_SHAKE = 16;

   private:
   float strength = 0;
};
