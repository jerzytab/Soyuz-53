#pragma once

// Rozgrywka: fale asteroid, statek obcych, pauza i oba zakonczenia

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <list>
#include <math.h>
#include <stdlib.h>
#include <string>

#include "Main.h"
#include "Animation.h"
#include "Asteroid.h"
#include "Board.h"
#include "Boss.h"
#include "Bullet.h"
#include "Collider.h"
#include "Dispatch.h"
#include "Effects.h"
#include "Intro.h"
#include "Leaderboard.h"
#include "Player.h"
#include "Settings.h"
#include "Sounds.h"

using namespace std;
using namespace sf;

const float SHOT_DELAY = 0.15f; // sekundy
const float SHIELD_TIME = 1;    // nietykalnosc na starcie i po zderzeniu
const int FULL_HULL = 100; // stan statku w procentach
const int LARGE_DAMAGE = 35;
const int SMALL_DAMAGE = 15;
const int PLAYER_RADIUS = 20;
const int LARGE_RADIUS = 25;
const int SMALL_RADIUS = 15;
const int BEAM_DAMAGE = 15;
const int BOSS_BONUS = 500;
const int PRAISE_EVERY = 100; // co tyle punktow pochwala z centrum
const float WAVE_BREAK = 2.5f;
const float VICTORY_CUT = 0.5f; // od upadku statku obcych do plakatu

// Duze asteroidy w fali na planszy szerokosci MIN_W; na szerszej jest ich proporcjonalnie wiecej
struct Wave
{
    int asteroids;
    float speed;
    const char *russian, *english;
};
const Wave WAVES[] = {
    {5, 1, "СВЯЗЬ УСТАНОВЛЕНА", "Contact established"},
    {7, 1.15f, "ВОЛНА 2: ИХ БОЛЬШЕ!", "Wave 2: there are more of them!"},
    {9, 1.3f, "ВОЛНА 3: ДЕРЖИТЕСЬ!", "Wave 3: hold on!"},
};
const int WAVE_COUNT = 3;
const int WAVE_SPAWN = 100; // srednio co tyle klatek dolatuje kolejna asteroida z fali

// Widok width x height na srodku ekranu; przy innych proporcjach zostaja pasy po bokach
View fitView(Vector2u size, float viewWidth, float viewHeight)
{
    View view(FloatRect(0, 0, viewWidth, viewHeight));
    float screenRatio = float(size.x) / size.y;
    float gameRatio = viewWidth / viewHeight;
    float width = 1, height = 1;

    if (screenRatio > gameRatio) width = gameRatio / screenRatio;
    else height = screenRatio / gameRatio;

    view.setViewport(FloatRect((1 - width) / 2, (1 - height) / 2, width, height));
    return view;
}

void playIntro(RenderWindow &window, const Font &font, Sounds &sounds, const Film &film, bool story)
{
    static bool storyShown = false; // historia raz na uruchomienie, odliczanie zawsze

    sounds.projector.play();
    bool playNow = story && !storyShown;
    bool skipped = playNow && !playStory(window, font, sounds, film);
    storyShown = storyShown || playNow;
    if (!skipped)
        playCountdown(window, font, sounds, film);
    sounds.projector.stop();
}

class Game
{
   public:
   Game(RenderWindow &window, Sounds &sounds, const Settings &settings)
       : window(window), sounds(sounds), settings(settings), board(fitView(window.getSize(), W, H)),
         density(W / MIN_W * settings.asteroids()), dispatch(sounds, now),
         sinceShot(now), sinceHit(now), sinceWave(now), sinceEnd(now), boss(settings.bossStrength())
   {
     window.setView(board);
     font.loadFromFile(SOVIET_FONT);
     fireBuffer.loadFromFile("music/fire.wav");
     bangLargeBuffer.loadFromFile("music/bangLarge.wav");
     bangSmallBuffer.loadFromFile("music/bangSmall.wav");
     fire.setBuffer(fireBuffer);
     bangLarge.setBuffer(bangLargeBuffer);
     bangSmall.setBuffer(bangSmallBuffer);
     for (Sound *sound : {&fire, &bangLarge, &bangSmall})
       sound->setVolume(settings.sounds());
   }

   ~Game()
   {
     for (auto e : entities)
       delete e;
   }

   void run()
   {
     playIntro(window, font, sounds, film, settings.story());
     sounds.sputnik.pause();

     Animation picture(art.ship.texture, 92);
     ship = new player();
     ship->settings(picture, 200, 200, 0, PLAYER_RADIUS);
     entities.push_back(ship);
     if (window.isOpen())
       startWave(0);

     Clock frame;
     while (window.isOpen() && playing)
     {
       readEvents();
       // Po dlugiej klatce czas gry nie przeskakuje
       float passed = min(0.1f, frame.restart().asSeconds());
       if (!paused)
       {
         now += passed;
         update();
       }
       draw();
       window.display();
     }

     for (Sound *sound : {&sounds.alarm, &sounds.launch, &sounds.bell, &sounds.saucer, &sounds.fanfare})
       sound->stop();
     sounds.sputnik.play();

     // Wyjscie w trakcie gry tez zapisuje wynik
     if (!ended)
       saveScore(score);
   }

   private:
   bool lost() const { return hull == 0; }
   bool fighting() const { return !lost() && !won; }
   bool bossHere() const { return wave == WAVE_COUNT; }

   void readEvents()
   {
     Event event;
     while (window.pollEvent(event))
     {
       if (event.type == Event::Closed)
         window.close();
       if (event.type == Event::LostFocus && fighting())
         setPause(true);
       if (event.type == Event::KeyPressed)
         pressKey(event.key.code);
       // Puszczenie, nie wcisniecie: menu tez reaguje na puszczenie Entera
       if (event.type == Event::KeyReleased && event.key.code == Keyboard::Return)
       {
         if (paused && pauseItem == 0)
           setPause(false);
         else if (paused || ended)
           playing = false;
       }
     }
   }

   void pressKey(Keyboard::Key key)
   {
     if (key == Keyboard::Escape && !fighting())
       playing = false;
     else if (key == Keyboard::Escape || (key == Keyboard::P && fighting()))
       setPause(!paused);
     else if (paused && (key == Keyboard::Up || key == Keyboard::Down))
     {
       pauseItem = key == Keyboard::Down;
       sounds.key.play();
     }
   }

   void setPause(bool pause)
   {
     if (pause == paused)
       return;
     paused = pause;
     pauseItem = 0;
     if (paused)
       sounds.hold();
     else
       sounds.resume();
   }

   void startWave(int number)
   {
     wave = number;
     waveOver = false;
     if (bossHere())
     {
       dispatch.send("ЦЕЛЬ ОБНАРУЖЕНА! ОГОНЬ!", "Target found! Fire!", true);
       sounds.alarm.play();
       return;
     }
     dispatch.send(WAVES[wave].russian, WAVES[wave].english, wave > 0);
     coming = max(1.f, round(WAVES[wave].asteroids * density));
     for (int i = (coming + 1) / 2; i > 0; i--)
       launchAsteroid();
   }

   // Kolejna duza asteroida fali. Pierwsza fala czeka na planszy, nastepne wlatuja z brzegu
   void launchAsteroid()
   {
     coming--;
     if (wave == 0 && now == 0)
     {
       addAsteroid(true, rand() % int(W), rand() % H);
       return;
     }
     // Lewy brzeg laczy sie z prawym, a gorny z dolnym
     bool nearSide = ship->x < 200 || ship->x > W - 200;
     if (nearSide)
       addAsteroid(true, rand() % int(W), 0);
     else
       addAsteroid(true, 0, rand() % H);
   }

   asteroid *addAsteroid(bool large, float x, float y)
   {
     // Kamien siega ok. 80-90% tekstury, stad 2.4 promienia
     int radius = large ? LARGE_RADIUS : SMALL_RADIUS;
     Animation rock(art.rocks[rand() % 3].texture, radius * 2.4f);
     asteroid *a = new asteroid();
     a->settings(rock, x, y, rand() % 360, radius);
     float speed = WAVES[min(wave, WAVE_COUNT - 1)].speed;
     a->dx *= speed;
     a->dy *= speed;
     entities.push_back(a);
     return a;
   }

   int countAsteroids() const
   {
     int count = 0;
     for (auto e : entities)
       count += e->name == "asteroid";
     return count;
   }

   void update()
   {
     steer();
     collide();
     if (fighting() && !bossHere())
       updateWave();
     if (bossHere())
       updateBoss();
     finish();

     for (auto i = entities.begin(); i != entities.end();)
     {
       Entity *e = *i;
       e->update();
       if (!e->life)
       {
         i = entities.erase(i);
         delete e;
       }
       else
         i++;
     }
     explosions.update();
     shake.update();
   }

   void steer()
   {
     bool active = window.hasFocus() && fighting();
     if (active && Mouse::isButtonPressed(Mouse::Left) && sinceShot.seconds() >= SHOT_DELAY)
     {
       Animation picture(art.bullet.texture, 24);
       bullet *b = new bullet();
       b->settings(picture, ship->x, ship->y, ship->angle, 1);
       entities.push_back(b);
       fire.play();
       sinceShot.restart();
     }
     if (active && Keyboard::isKeyPressed(Keyboard::D)) ship->angle += 3;
     if (active && Keyboard::isKeyPressed(Keyboard::A)) ship->angle -= 3;
     ship->thrust = active && Keyboard::isKeyPressed(Keyboard::W);
   }

   void collide()
   {
     for (auto a : entities)
       for (auto b : entities)
       {
         if (!a->life || !b->life || !isCollide(a, b))
           continue;
         if (a->name == "asteroid" && b->name == "bullet")
         {
           b->life = false;
           breakAsteroid(a);
         }
         if (a->name == "player" && b->name == "asteroid" && vulnerable())
         {
           b->life = false;
           explosions.add(b->x, b->y, b->R / LARGE_RADIUS, ROCK_LIGHT, ROCK_DARK);
           damage(b->R == LARGE_RADIUS ? LARGE_DAMAGE : SMALL_DAMAGE);
         }
       }
   }

   void breakAsteroid(Entity *rock)
   {
     rock->life = false;
     explosions.add(rock->x, rock->y, rock->R / LARGE_RADIUS, ROCK_LIGHT, ROCK_DARK);
     addScore(10);
     if (rock->R == LARGE_RADIUS)
     {
       bangLarge.play();
       for (int i = 0; i < 2; i++)
         addAsteroid(false, rock->x, rock->y);
     }
     else
       bangSmall.play();
   }

   void addScore(int points)
   {
     if (!fighting()) // pociski w locie po koncu gry juz nie licza sie do wyniku
       return;
     score += points;
     if (bossHere() || score % PRAISE_EVERY != 0)
       return;
     const char *praise[][2] = {
         {"ОТЛИЧНАЯ РАБОТА, СОЮЗ!", "Excellent work, Soyuz!"},
         {"ТАК ДЕРЖАТЬ!", "Keep it up!"},
         {"МОСКВА ГОРДИТСЯ ВАМИ!", "Moscow is proud of you!"},
     };
     auto &words = praise[(score / PRAISE_EVERY - 1) % 3];
     dispatch.send(words[0], words[1]);
   }

   bool vulnerable() const { return fighting() && sinceHit.seconds() >= SHIELD_TIME; }

   void damage(int percent)
   {
     bangLarge.play();
     hull = max(0, hull - percent);
     shake.hit(percent > SMALL_DAMAGE ? 12 : 6);
     if (lost())
     {
       explosions.add(ship->x, ship->y, 3, CREAM, RED);
       shake.hit(ScreenShake::MAX_SHAKE);
       dispatch.send("СВЯЗЬ ПОТЕРЯНА...", "Contact lost...", true);
       sounds.alarm.stop();
     }
     else if (hull <= LARGE_DAMAGE)
     {
       dispatch.send("КРИТИЧЕСКОЕ ПОВРЕЖДЕНИЕ!", "Critical damage!", true);
       sounds.alarm.play();
     }
     else
       dispatch.send("КОРПУС ПОВРЕЖДЁН!", "Hull damaged!", true);
     sinceHit.restart();
   }

   void updateWave()
   {
     int left = countAsteroids();
     if (coming > 0 && (left < 2 || rand() % int(WAVE_SPAWN / density) == 0))
       launchAsteroid();
     else if (coming == 0 && left == 0 && !waveOver)
     {
       waveOver = true;
       sinceWave.restart();
     }
     if (waveOver && sinceWave.seconds() > WAVE_BREAK)
       startWave(wave + 1);
   }

   void updateBoss()
   {
     if (boss.update(ship->x, ship->y) && fighting())
     {
       if (boss.phase == Boss::Aiming)
         sounds.saucer.play();
       if (boss.phase == Boss::Firing)
         sounds.hit.play();
       if (boss.phase == Boss::Hunting && countAsteroids() < 6)
         throwAsteroids(boss.angry() ? 2 : 1);
     }

     if (boss.phase == Boss::Falling && rand() % 9 == 0)
     {
       explosions.add(boss.x + randomBetween(-120, 120), boss.y + randomBetween(-45, 45), randomBetween(0.6f, 1.6f), CREAM, RED);
       shake.hit(8);
       bangLarge.play();
     }

     for (auto e : entities)
     {
       if (e->name != "bullet" || !e->life || !boss.touches(e->x, e->y, 0))
         continue;
       e->life = false;
       explosions.add(e->x, e->y, 0.2f, CREAM, GOLD);
       bangSmall.play();
       if (!fighting())
         continue;
       if (boss.phase != Boss::Arriving)
         addScore(10);
       if (boss.hit())
         win();
     }

     if (vulnerable() && boss.touches(ship->x, ship->y, PLAYER_RADIUS * 0.6f))
       damage(LARGE_DAMAGE);
     else if (vulnerable() && boss.beamHits(ship->x, ship->y, PLAYER_RADIUS * 0.5f))
       damage(BEAM_DAMAGE);
   }

   // Statek obcych ciska male asteroidy w strone gracza
   void throwAsteroids(int count)
   {
     float aim = atan2(ship->y - boss.y, ship->x - boss.x);
     for (int i = 0; i < count; i++)
     {
       float angle = aim + (i - (count - 1) / 2.f) * 0.7f;
       asteroid *a = addAsteroid(false, boss.x + cos(angle) * 100, boss.y + sin(angle) * 60);
       a->dx = cos(angle) * 4;
       a->dy = sin(angle) * 4;
     }
   }

   void win()
   {
     score += BOSS_BONUS;
     won = true;
     sounds.alarm.stop();
     sounds.saucer.stop();
     dispatch.send("ЦЕЛЬ УНИЧТОЖЕНА! УРА!", "Target destroyed! Hooray!", false, true);
     for (auto e : entities)
       if (e->name == "asteroid")
       {
         e->life = false;
         explosions.add(e->x, e->y, e->R / LARGE_RADIUS, ROCK_LIGHT, ROCK_DARK);
       }
   }

   // Zapis wyniku i dzwieki zakonczenia; przy wygranej najpierw spada statek obcych
   void finish()
   {
     if (!ended && (lost() || boss.phase == Boss::Gone))
     {
       place = saveScore(score);
       ended = true;
       sinceEnd.restart();
     }
     if (!ended)
       return;
     if (!sounded && sinceEnd.seconds() >= (won ? VICTORY_CUT : GAME_OVER_CUT))
     {
       bangLarge.play();
       (won ? sounds.fanfare : sounds.bell).play();
       sounded = true;
     }
     if (won && sounded && rand() % 30 == 0) // salut nad Moskwa
       explosions.add(randomBetween(W * 0.5f, W), randomBetween(10, 110), randomBetween(0.7f, 1.5f), GOLD, RED);
   }

   void draw()
   {
     const View shaken = settings.shake() && !paused ? shake.apply(board) : board;
     window.clear(DARK_RED); // pasy po bokach planszy
     if (won && sounded)
     {
       window.setView(board);
       drawVictory(window, font, art, score, place, sinceEnd.seconds() - VICTORY_CUT);
       explosions.draw(window);
     }
     else
       drawBoard(shaken);
     if (paused)
       drawPause(window, font, pauseItem);
     film.drawPrint(window);
   }

   void drawBoard(const View &shaken)
   {
     window.setView(shaken);
     drawCosmos(window, art, ScreenShake::MAX_SHAKE, now);
     window.setView(board);
     // Pod obiektami, zeby ich nie zaslanial
     drawHud(window, font, score, hull, hull <= LARGE_DAMAGE);
     if (bossHere())
       drawBossHealth(window, font, float(boss.health) / boss.maxHealth);
     else
       drawWave(window, font, wave + 1, WAVE_COUNT);
     dispatch.draw(window, font, art.crew, art.pilots);

     window.setView(shaken);
     if (bossHere())
       boss.draw(window, art.saucer, art.beam);
     // Statek miga, dopoki jest nietykalny
     int shieldMs = sinceHit.seconds() * 1000;
     bool shipVisible = !lost() && (won || shieldMs >= SHIELD_TIME * 1000 || shieldMs / 150 % 2 == 0);
     if (shipVisible && ship->thrust)
       drawFlame(window, ship->x, ship->y, ship->angle);
     for (auto e : entities)
       if (e != ship || shipVisible)
         e->draw(window);
     explosions.draw(window);
     window.setView(board);
     if (lost())
       drawGameOver(window, font, art, score, place, sinceEnd.seconds());
   }

   RenderWindow &window;
   Sounds &sounds;
   const Settings &settings;
   const View board;
   const float density; // ile razy wiecej asteroid niz na zwyklej planszy

   BoardArt art;
   const Film film;
   Font font;
   SoundBuffer fireBuffer, bangLargeBuffer, bangSmallBuffer;
   Sound fire, bangLarge, bangSmall;

   float now = 0; // sekundy gry bez pauz
   Dispatch dispatch;
   Stopwatch sinceShot, sinceHit, sinceWave, sinceEnd;

   list<Entity *> entities;
   player *ship = nullptr;
   Boss boss;
   Explosions explosions;
   ScreenShake shake;

   int score = 0, hull = FULL_HULL, place = 0;
   int wave = 0, coming = 0; // coming: asteroidy fali, ktore jeszcze nie wlecialy
   bool waveOver = false;
   bool playing = true, paused = false;
   int pauseItem = 0;
   bool won = false, ended = false, sounded = false;
};
