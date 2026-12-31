#pragma once

// Animacje rozgrywki: wybuchy i wstrzas ekranu. Czas liczony w klatkach (60/s), jak ruch w grze.
// Wybuchy i odlamki to wycinki z plakatow

#include "SFML/Graphics.hpp"
#include "Main.h"
#include "Poster.h"
#include "Soviet.h"
#include <math.h>
#include <stdlib.h>
#include <vector>

using namespace std;
using namespace sf;

// Paski klatek: szesc faz wybuchu, cztery ognia i rozne skrawki plakatow
struct EffectArt
{
    static const int BLAST_FRAMES = 6, SCRAPS = 12;
    Poster blast{"effects/blast.png"}, scraps{"effects/scraps.png"};
};

// Z czego leca odlamki; liczby to numery skrawkow na pasku
enum Debris { STONE, METAL, SCRAP };
const vector<int> DEBRIS[] = {{0, 1, 2, 3, 10}, {4, 5, 6, 7, 10}, {7, 8, 9, 10, 11}};
const int FLAME_SCRAP = 10;

struct Particle
{
    Vector2f position, speed;
    float angle, spin, size; // size: polowa boku
    int age, lifetime;
    int scrap;
};

struct Burst
{
    Vector2f position;
    float angle, size; // size: promien
    int age;
};

inline float randomBetween(float a, float b)
{
    return a + (b - a) * rand() / RAND_MAX;
}

class Explosions
{
   public:
   // power: 1 to duza asteroida
   void add(float x, float y, float power, Debris debris)
   {
     bursts.push_back({Vector2f(x, y), randomBetween(0, 360), 30 + 32 * power, 0});
     const vector<int> &kinds = DEBRIS[debris];
     for (int i = 0; i < 14 * power; i++)
     {
       Particle p;
       float direction = randomBetween(0, 360) * DEGTORAD;
       float speed = randomBetween(0.8f, 5) * (0.6f + 0.4f * power);
       p.position = Vector2f(x, y);
       p.speed = Vector2f(cos(direction) * speed, sin(direction) * speed);
       p.angle = randomBetween(0, 360);
       p.spin = randomBetween(-12, 12);
       p.size = randomBetween(7, 14) * (0.7f + 0.3f * power);
       p.age = 0;
       p.lifetime = randomBetween(25, 55);
       p.scrap = kinds[rand() % kinds.size()];
       particles.push_back(p);
     }
   }

   // Plomyk ciagnacy sie za rakieta
   void spark(float x, float y)
   {
     Vector2f speed(randomBetween(-0.7f, 0.7f), randomBetween(-0.7f, 0.7f));
     particles.push_back({Vector2f(x, y), speed, randomBetween(0, 360), randomBetween(-8, 8), randomBetween(5, 10), 0,
                          int(randomBetween(14, 30)), FLAME_SCRAP});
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

   // Po jednej tablicy wierzcholkow na obrazek, wiec to dwa rysowania na klatke
   void draw(RenderTarget &target, const EffectArt &art) const
   {
     VertexArray blasts(Quads), scraps(Quads);
     for (const Burst &b : bursts)
     {
       const float grow = 0.8f + 0.2f * easeOut(b.age / 8.f);
       addPicture(blasts, art.blast, EffectArt::BLAST_FRAMES, b.age * EffectArt::BLAST_FRAMES / BURST_LIFE,
                  b.position, b.angle, b.size * grow);
     }
     for (const Particle &p : particles) // skrawki maleja pod koniec
     {
       const float left = 1 - float(p.age) / p.lifetime;
       addPicture(scraps, art.scraps, EffectArt::SCRAPS, p.scrap, p.position, p.angle, p.size * min(1.f, left * 2.5f));
     }
     target.draw(blasts, &art.blast.texture);
     target.draw(scraps, &art.scraps.texture);
   }

   private:
   static void addPicture(VertexArray &shapes, const Poster &strip, int frames, int frame, Vector2f middle, float angle, float half)
   {
     const float side = strip.width() / frames;
     Transform turn;
     turn.rotate(angle);
     for (Vector2f corner : {Vector2f(-1, -1), Vector2f(1, -1), Vector2f(1, 1), Vector2f(-1, 1)})
       shapes.append(Vertex(middle + turn.transformPoint(corner * half),
                            Vector2f((frame + 0.5f + corner.x * 0.49f) * side, (0.5f + corner.y * 0.49f) * side)));
   }

   static const int BURST_LIFE = 26;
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
