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

// Kolory skrawkow papieru z asteroid
const Color ROCK_LIGHT = CREAM;
const Color ROCK_DARK(150, 140, 62);

struct Particle
{
    Vector2f position, speed;
    float angle, spin, size;
    int age, lifetime;
    bool star; // gwiazdka albo trojkatny odlamek
    Color color;
};

// Kolczasty rozblysk, ktory rosnie i znika jak wycinanka
struct Burst
{
    Vector2f position;
    float angle, size;
    int age;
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
     bursts.push_back({Vector2f(x, y), randomBetween(0, 360), 24 + 24 * power, 0});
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

   // Iskra ciagnaca sie za rakieta
   void spark(float x, float y)
   {
     Vector2f speed(randomBetween(-0.7f, 0.7f), randomBetween(-0.7f, 0.7f));
     particles.push_back({Vector2f(x, y), speed, randomBetween(0, 360), randomBetween(-8, 8), randomBetween(4, 9), 0,
                          int(randomBetween(14, 30)), true, rand() % 3 ? GOLD : SAND});
   }

   void update()
   {
     for (Burst &b : bursts)
       b.age++;
     while (!bursts.empty() && bursts.front().age >= BURST_LIFE)
       bursts.erase(bursts.begin());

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
     for (const Burst &b : bursts)
     {
       float grow = easeOut(b.age / 7.f), hole = max(0.f, (b.age - 7.f) / (BURST_LIFE - 7));
       auto layer = [&](float scale, Color color)
       {
         const int corners = 22;
         auto corner = [&](int i, float inner)
         {
           float a = (b.angle + i * 360.f / corners) * DEGTORAD;
           float r = b.size * grow * (i % 2 ? 0.55f : i % 4 ? 0.85f : 1);
           r = inner < 0 ? r * scale : min(r * scale, b.size * inner);
           return Vertex(b.position + Vector2f(cos(a) * r, sin(a) * r), color);
         };
         for (int i = 0; i < corners; i++) // pierscien: srodek wycina sie od wewnatrz
           for (Vertex v : {corner(i, hole), corner(i, -1), corner(i + 1, -1), corner(i, hole), corner(i + 1, -1), corner(i + 1, hole)})
             shapes.append(v);
       };
       layer(1.1f, INK);
       layer(1, RED);
       layer(0.72f, GOLD);
       layer(0.42f, CREAM);
     }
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
   static const int BURST_LIFE = 18;
   vector<Particle> particles;
   vector<Burst> bursts;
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
