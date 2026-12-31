#pragma once

// Muzyka w tle: piosenki leca po kolei w losowej kolejnosci, a walka z bossem ma swoja

#include <SFML/Audio.hpp>
#include "Soviet.h"
#include <algorithm>
#include <math.h>
#include <random>
#include <string>
#include <vector>

using namespace std;
using namespace sf;

struct Song
{
    const char *file, *russian, *english; // bez tytulu nie ma tabliczki
    float gain; // wyrownuje glosnosc nagran
};
const Song SONGS[] = {
    {"music/sacred-war.ogg", "СВЯЩЕННАЯ ВОЙНА", "The Sacred War", 1},
    {"music/music0.ogg", nullptr, nullptr, 0.8f},
    {"music/enthusiasts.ogg", "МАРШ ЭНТУЗИАСТОВ", "March of the Enthusiasts", 1},
    {"music/warszawianka.ogg", "ВАРШАВЯНКА", "Whirlwinds of Danger", 0.8f},
    {"music/life-is-better.ogg", "ЖИТЬ СТАЛО ЛУЧШЕ", "Life Has Become Better", 1.1f},
    {"music/slavianka.ogg", "ПРОЩАНИЕ СЛАВЯНКИ", "Farewell of Slavianka", 1.9f},
};
const int SONG_COUNT = 6;
const int BOSS_SONG = 0; // finalowy boss
const int MOON_SONG = 3; // boss Ksiezyca
const int ORBIT_SONG = 2; // statek obcych
const int ENDING_SONG = 5; // zakonczenie: marsz, ktorym witano wracajacych z frontu
const int FIRST_SONG = 1; // gra po wlaczeniu gry

// Music potrafi tylko sciszac, a ciche nagrania trzeba podglosnic
class AmplifiedMusic: public Music
{
   public:
   ~AmplifiedMusic() { stop(); } // watek nagrania nie moze przezyc bufora louder
   float gain = 1; // zmieniac tylko po zatrzymaniu

   protected:
   bool onGetData(Chunk &data) override
   {
     bool more = Music::onGetData(data);
     louder.resize(data.sampleCount);
     for (size_t i = 0; i < louder.size(); i++)
       louder[i] = max(-32767.f, min(32767.f, data.samples[i] * gain));
     data.samples = louder.data();
     return more;
   }

   private:
   vector<Int16> louder;
};

class Jukebox
{
   public:
   Jukebox() { font.loadFromFile(SOVIET_FONT); }

   void setVolume(float percent)
   {
     volume = percent;
     music.setVolume(volume * level);
   }

   // Boss: jego piosenka gra w petli az do calm
   void battle(int song)
   {
     fighting = true;
     battleSong = song;
     change(song, 0);
   }

   // Powrot do zwyklej listy po tylu sekundach ciszy
   void calm(float silence)
   {
     if (!fighting)
       return;
     fighting = false;
     change(pick(), silence);
   }

   // Raz na klatke: pilnuje konca piosenki i przejsc miedzy nimi
   void update()
   {
     float passed = min(0.1f, frame.restart().asSeconds());
     if (next < 0 && music.getStatus() == Music::Stopped)
       change(fighting ? battleSong : pick(), playing < 0 ? 0 : SONG_BREAK);
     if (next < 0)
       return;

     level = max(0.f, level - passed / FADE_OUT);
     music.setVolume(volume * level);
     if (level > 0 && music.getStatus() == Music::Playing)
       return;
     music.stop();
     wait -= passed;
     if (wait <= 0)
       start();
   }

   // Tabliczka z tytulem wjezdza z prawej strony, gdy zaczyna sie piosenka
   void draw(RenderTarget &target) const
   {
     float t = sinceStart.getElapsedTime().asSeconds();
     if (playing < 0 || next >= 0 || !SONGS[playing].russian || t > TITLE_TIME)
       return;
     const View &view = target.getView();
     float right = view.getCenter().x + view.getSize().x / 2, y = view.getCenter().y - view.getSize().y / 2 + 84;
     float x = right - WIDTH + (WIDTH + 30) * (1 - min(easeOut(t / 0.4f), easeOut((TITLE_TIME - t) / 0.4f)));

     drawPolygon(target, {{x - 8, y - 6}, {x + WIDTH + 40, y - 10}, {x + WIDTH + 40, y + 68}, {x + 14, y + 66}}, INK);
     drawPolygon(target, {{x, y}, {x + WIDTH + 40, y - 4}, {x + WIDTH + 40, y + 62}, {x + 19, y + 60}}, CREAM);
     // Krecaca sie plyta
     for (auto disc : {make_pair(25.f, INK), make_pair(10.f, RED), make_pair(2.f, CREAM)})
     {
       CircleShape circle(disc.first, 40);
       circle.setOrigin(disc.first, disc.first);
       circle.setPosition(x + 50, y + 29);
       circle.setFillColor(disc.second);
       target.draw(circle);
     }
     for (float side : {0.f, 3.1415927f})
     {
       float a = t * 5 + side;
       Vector2f middle(x + 50, y + 29);
       drawPolygon(target, {middle + Vector2f(cos(a), sin(a)) * 13.f, middle + Vector2f(cos(a - 0.2f), sin(a - 0.2f)) * 23.f,
                            middle + Vector2f(cos(a + 0.2f), sin(a + 0.2f)) * 23.f}, SAND);
     }
     drawLabel(target, font, SONGS[playing].russian, 22, x + 88, y + 5, RED);
     drawLabel(target, font, SONGS[playing].english, 14, x + 89, y + 34, INK);
   }

   private:
   static constexpr float FADE_OUT = 1;     // sekundy sciszania
   static constexpr float SONG_BREAK = 0.8f; // cisza miedzy piosenkami
   static constexpr float TITLE_TIME = 5;
   static constexpr float WIDTH = 410;

   void change(int song, float silence)
   {
     next = song;
     wait = silence;
   }

   void start()
   {
     playing = next;
     next = -1;
     level = 1;
     music.gain = SONGS[playing].gain;
     if (music.openFromFile(SONGS[playing].file))
       music.play();
     music.setVolume(volume);
     sinceStart.restart();
   }

   // Tasuje cala liste dopiero, gdy wszystkie juz zagraly; nigdy dwa razy to samo z rzedu
   int pick()
   {
     if (playing < 0)
       return last = FIRST_SONG;
     if (queue.empty())
     {
       for (int i = 0; i < SONG_COUNT; i++)
         if (i != BOSS_SONG && !(firstRound && i == FIRST_SONG))
           queue.push_back(i);
       firstRound = false;
       shuffle(queue.begin(), queue.end(), random);
       if (queue.back() == last)
         swap(queue.front(), queue.back());
     }
     last = queue.back();
     queue.pop_back();
     return last;
   }

   Font font;
   AmplifiedMusic music;
   vector<int> queue; // nastepna jest na koncu
   mt19937 random{random_device{}()};
   int playing = -1, next = -1, last = -1; // numery w SONGS
   int battleSong = BOSS_SONG;
   bool fighting = false, firstRound = true;
   float volume = 100, level = 1, wait = 0;
   Clock frame, sinceStart;
};
