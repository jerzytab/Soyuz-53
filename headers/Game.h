#pragma once

// Rozgrywka: fale asteroid, statek obcych, pauza i oba zakonczenia

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <list>
#include <memory>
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
#include "Minion.h"
#include "HeartBoss.h"
#include "MoonBoss.h"
#include "Player.h"
#include "Rocket.h"
#include "Progress.h"
#include "Settings.h"
#include "Sounds.h"
#include "Newspaper.h"
#include "StarBoss.h"
#include "Stories.h"
#include "Ending.h"
#include "Victory.h"

using namespace std;
using namespace sf;

const float SHIELD_TIME = 1.4f;    // nietykalnosc na starcie i po zderzeniu
const int CRITICAL_HULL = 40;
const int FULL_HULL = 100; // stan statku w procentach
const int LARGE_DAMAGE = 25;
const int SMALL_DAMAGE = 15;
const int PLAYER_RADIUS = 20;
const int LARGE_RADIUS = 25;
const int SMALL_RADIUS = 15;
const int BEAM_DAMAGE = 15;
const int BOLT_DAMAGE = 10;
const int MINION_DAMAGE = 15;
const int BUMP_DAMAGE = 5;       // uderzenie w grunt albo w sufit, na kazdym poziomie tyle samo
const float BUMP_DELAY = 0.5f;  // tyle sekund do nastepnego
const float DASH_SHIELD = 0.3f; // nietykalnosc w trakcie uniku
const int FULL_CHARGE = 100;    // superatak laduje sie celnymi strzalami
const int HIT_CHARGE = 4;
const int BOSS_CHARGE = 2;      // w bossa trudno nie trafic
const float ROCK_TOUGHNESS = 0.6f; // slabszy pocisk musi trafic duza asteroide dwa razy
const int RAM_POWER = 4;        // taran w bossa
const float NOSE = 40;           // od srodka statku do lufy
const float POP = 1.4f;          // o tyle dym trafienia jest wiekszy od pocisku
const float FLASH_TIME = 0.08f;  // blysk przy lufie
const float SHIELD_RADIUS = 72, REFLECTED_POWER = 2;
const float SPUTNIK_DISTANCE = 82, SPUTNIK_DELAY = 0.24f;
const int SALVO_ROCKETS = 12;
const int ROCKET_BOSS_HITS = 2; // za tyle zwyklych trafien liczy sie rakieta w bossa
const float SUPER_TITLE = 0.55f;
const int BOSS_BONUS = 500;
const int PRAISE_EVERY = 100; // co tyle punktow pochwala z centrum
const float WAVE_BREAK = 2.5f;
const float FLIGHT_SPEED = 2.6f; // przesuw sciany we wnetrzu statku, w pikselach na klatke

// Duze asteroidy na planszy szerokosci MIN_W (na szerszej proporcjonalnie wiecej) i mini przeciwnicy
struct Wave
{
    int asteroids;
    float speed;
    int minions[MINION_KINDS]; // kolejnosc jak w MinionKind
    const char *russian, *english;
};
const int WAVE_COUNT = 3;

struct Mission
{
    const char *place, *englishPlace, *russian, *english; // plansza przed misja
    Place where;
    int song; // gra podczas walki z bossem
    Wave waves[WAVE_COUNT];
    const char *russianEnd, *englishEnd; // komunikat po pokonaniu bossa
};
const Mission MISSIONS[] = {
    {"ЛУНА", "The Moon", "СЛЕД ВЕДЁТ НА ЛУНУ. ТАМ СТАРЫЙ МИР!",
     "The trail leads to the Moon, where the old world is hiding!", MOON, MOON_SONG, {
        {3, 1, {0, 0, 0, 1, 0, 0}, "МЫ НА ЛУНЕ. ОСТОРОЖНО!", "We are on the Moon. Be careful!"},
        {3, 1.1f, {0, 0, 0, 1, 1, 1}, "ВОЛНА 2: ОНИ СТРЕЛЯЮТ!", "Wave 2: they are shooting!"},
        {4, 1.2f, {0, 0, 0, 2, 1, 1}, "ВОЛНА 3: РЫЦАРИ ИДУТ!", "Wave 3: the knights are coming!"},
    }, "ЛУНА СВОБОДНА! УРА!", "The Moon is free! Hooray!"},
    {"ОРБИТА", "Earth orbit", "ВРАГ ЛЕТИТ К ЗЕМЛЕ. ЗАЩИТИМ РОДИНУ!",
     "The enemy is flying to Earth. Defend the Motherland!", ORBIT, ORBIT_SONG, {
        {4, 1, {1, 0, 0, 0, 0, 0}, "СВЯЗЬ УСТАНОВЛЕНА", "Contact established"},
        {5, 1.1f, {1, 2, 0, 0, 0, 0}, "ВОЛНА 2: ЗА ВАМИ ПОГОНЯ!", "Wave 2: you are being hunted!"},
        {6, 1.2f, {2, 1, 2, 0, 0, 0}, "ВОЛНА 3: ОСТОРОЖНО, МИНЫ!", "Wave 3: watch out for the mines!"},
    }, "ТАРЕЛКА СБИТА! ЛЕТИМ ВНУТРЬ!", "The saucer is down! We are flying inside!"},
    {"КОРАБЛЬ", "The alien ship", "ВНУТРИ БЬЁТСЯ СЕРДЦЕ ЗВЕЗДЫ!",
     "The saucer is down, but the heart of the star still beats inside!", SHIP, BOSS_SONG, {
        {3, 1.1f, {0, 0, 0, 0, 0, 0, 1, 1, 0}, "МЫ ВНУТРИ КОРАБЛЯ!", "We are inside the ship!"},
        {4, 1.2f, {0, 0, 0, 0, 0, 0, 1, 1, 2}, "ВОЛНА 2: ГЛАЗА НА ПОТОЛКЕ!", "Wave 2: eyes on the ceiling!"},
        {4, 1.3f, {0, 0, 0, 0, 0, 0, 2, 2, 1}, "ВОЛНА 3: МАШИНЫ АТАКУЮТ!", "Wave 3: the machines attack!"},
    }, "ЦЕЛЬ УНИЧТОЖЕНА! УРА!", "Target destroyed! Hooray!"},
};
const int MISSION_COUNT = 3;
const float CARD_LENGTH = 5; // sekundy planszy przed misja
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

// Historia misji, raz na uruchomienie programu; przed pierwsza misja takze odliczanie
void playIntro(RenderWindow &window, const Font &font, Sounds &sounds, const Film &film, const BoardArt &art, int mission, bool story)
{
    static bool shown[MISSION_COUNT] = {};

    sounds.projector.play();
    bool playNow = story && !shown[mission];
    bool skipped = playNow && !playStory(window, font, sounds, film, art, STORIES[mission]);
    shown[mission] = shown[mission] || playNow;
    if (mission == 0 && !skipped)
        playCountdown(window, font, sounds, film);
    sounds.projector.stop();
}

class Game
{
   public:
   Game(RenderWindow &window, Sounds &sounds, const Settings &settings, int commander = 0)
       : window(window), sounds(sounds), settings(settings), commander(commander), who(COMMANDERS[commander]), board(fitView(window.getSize(), W, H)),
         density(W / MIN_W * settings.challenge().asteroids), dispatch(sounds, now),
         sinceShot(now), sinceHit(now), sinceWave(now), sinceMinion(now), sinceEnd(now), sinceDash(now), sinceSputnik(now), sinceBump(now)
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

   // first: misja, od ktorej zaczyna sie gra
   void run(int first = 0)
   {
     playIntro(window, font, sounds, film, art, first, settings.story());
     sounds.sputnik.pause();

     Animation picture(art.ship.texture, 92);
     ship = new player();
     ship->settings(picture, 200, 200, 0, PLAYER_RADIUS);
     entities.push_back(ship);
     if (window.isOpen())
       startMission(first);

     Clock frame;
     while (window.isOpen() && playing)
     {
       readEvents();
       // Po dlugiej klatce czas gry nie przeskakuje
       float passed = min(0.1f, frame.restart().asSeconds());
       if (!paused && timeFlows(passed))
       {
         now += passed;
         update();
       }
       draw();
       sounds.music.update();
       window.display();
     }

     for (Sound *sound : {&sounds.alarm, &sounds.launch, &sounds.bell, &sounds.saucer, &sounds.fanfare, &sounds.salvo})
       sound->stop();
     sounds.sputnik.play();
     sounds.music.calm(0);

     // Wyjscie w trakcie gry tez zapisuje wynik
     if (!ended)
       saveScore(score, savedScore, commander + 1);
   }

   private:
   bool lost() const { return hull == 0; }
   bool fighting() const { return !lost() && !won; }
   // Po przegranej widac juz «Ещё раз!»
   bool choosing() const { return ended && !won && sinceEnd.seconds() >= GAME_OVER_CHOICE; }
   bool bossHere() const { return wave == WAVE_COUNT; }
   bool lastMission() const { return mission == MISSION_COUNT - 1; }
   const Mission &stage() const { return MISSIONS[mission]; }

   void readEvents()
   {
     Event event;
     while (window.pollEvent(event))
     {
       if (event.type == Event::Closed)
         window.close();
       if (event.type == Event::LostFocus && fighting())
         setPause(true);
       if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Right)
         superAttack();
       if (event.type == Event::KeyPressed)
         pressKey(event.key.code);
       // Puszczenie, nie wcisniecie: menu tez reaguje na puszczenie Entera
       if (event.type == Event::KeyReleased && event.key.code == Keyboard::Return)
       {
         if (choosing())
         {
           if (overItem == 0)
             retry();
           else
             playing = false;
         }
         else if (!paused && card > 0)
         {
           if (card < CARD_LENGTH - 0.5f) // puszczenie Entera, ktorym gracz skonczyl historie, nie pomija planszy
             card = 0;
         }
         else if (paused && pauseItem == 0)
           setPause(false);
         else if (paused || (ended && won))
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
     else if (choosing() && (key == Keyboard::Up || key == Keyboard::Down))
     {
       overItem = key == Keyboard::Down;
       sounds.key.play();
     }
     else if (key == Keyboard::Space)
       dash();
     else if (key == Keyboard::E)
       superAttack();
   }

   // Unik: na wprost, a z wcisnietym A albo D w bok
   void dash()
   {
     if (paused || card > 0 || !fighting() || sinceDash.seconds() < who.dashDelay)
       return;
     int side = Keyboard::isKeyPressed(Keyboard::D) - Keyboard::isKeyPressed(Keyboard::A);
     ship->dash(ship->angle + side * 90);
     sounds.dash.play();
     sinceDash.restart();
     rammedBoss = false;
   }

   void superAttack()
   {
     if (paused || card > 0 || !fighting() || charge < FULL_CHARGE)
       return;
     charge = 0;
     titleShown = true;
     freeze = SUPER_TITLE;
     attackEnd = now + who.attackSeconds;
     if (who.attack == KATYUSHA)
       rocketsLeft = SALVO_ROCKETS;
     for (auto e : entities)
       if (e->name == "bolt" && who.attack != SHIELD) // tarcza ma co odbijac
       {
         e->life = false;
         explosions.add(e->x, e->y, 0.2f, SCRAP);
       }
     sounds.salvo.play();
     sounds.launch.play();
   }

   // Trwajacy superatak nie laduje nastepnego
   void addCharge(float points)
   {
     if (charge >= FULL_CHARGE || !fighting() || attackLeft() > 0)
       return;
     charge = min(float(FULL_CHARGE), charge + points);
     if (charge == FULL_CHARGE)
       dispatch.send(who.ready[0], who.ready[1], false, true);
   }

   float attackLeft() const { return max(0.f, attackEnd - now); }
   bool active(SuperAttack attack) const { return who.attack == attack && attackLeft() > 0 && fighting(); }
   bool ramming() const { return who.rams && fighting() && sinceDash.seconds() < DASH_SHIELD; }

   // Mocne trafienie zatrzymuje gre na mgnienie; dluzsze wygrywa
   void stopTime(float seconds) { freeze = max(freeze, seconds); }

   // false, gdy w tej klatce ekranu gra stoi: po mocnym trafieniu w zwolnionym tempie albo pod plansza misji
   bool timeFlows(float passed)
   {
     if (card > 0)
     {
       card -= passed;
       return false;
     }
     if (freeze > 0)
     {
       freeze -= passed;
       return false;
     }
     titleShown = false;
     if (slow <= 0)
       return true;
     slow -= passed;
     return ++slowFrame % 3 == 0;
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

   void startMission(int number)
   {
     mission = number;
     startScore = score;
     startTime = now;
     hits = kills = 0;
     startCharge = charge;
     const Place where = stage().where;
     GROUND = where == MOON ? 690 : where == SHIP ? 722 : 0;
     CEILING = where == SHIP ? 64 : 0;
     GRAVITY = where == MOON ? 0.012f : 0;
     clearEnemies();
     if (where == MOON)
       boss.reset(new MoonBoss(settings.challenge()));
     else if (where == ORBIT)
       boss.reset(new StarBoss(settings.challenge()));
     else
       boss.reset(new HeartBoss(settings.challenge()));
     attackEnd = 0;
     bossWounds = 0;
     ship->power = who.thrust;
     ship->maxSpeed = who.maxSpeed;
     hull = FULL_HULL;
     ship->x = 200;
     ship->y = 200;
     ship->dx = ship->dy = 0;
     sinceHit.restart();
     card = CARD_LENGTH;
     startWave(0);
     sounds.alarm.stop();
     sounds.hit.play();
   }

   // Ta sama misja z wynikiem i ladunkiem, z jakimi gracz do niej wszedl. Po smierci w walce z bossem wraca prosto do niego
   void retry()
   {
     for (auto e : entities)
       if (e != ship)
         e->life = false;
     ship->angle = 0;
     ship->trail.clear();
     const bool atBoss = bossHere();
     if (atBoss)
       sounds.music.calm(0);
     sounds.bell.stop();
     sounds.saucer.stop();
     ended = sounded = titleShown = false;
     freeze = slow = 0;
     rocketsLeft = overItem = 0;
     score = startScore;
     charge = startCharge;
     attempts++;
     const Checkpoint before = checkpoint;
     startMission(mission);
     if (!atBoss)
       return;
     clearEnemies();
     explosions = Explosions();
     card = 0;
     score = before.score;
     charge = before.charge;
     hits = before.hits;
     kills = before.kills;
     startTime = now - before.seconds;
     startWave(WAVE_COUNT);
   }

   void startWave(int number)
   {
     wave = number;
     waveOver = false;
     if (bossHere())
     {
       sounds.music.battle(stage().song);
       checkpoint = {score, hits, kills, charge, now - startTime};
       hull = FULL_HULL; // do ostatniej walki statek leci naprawiony
       dispatch.send("КОРПУС ПОЧИНЕН. ЦЕЛЬ РЯДОМ!", "Hull repaired. The target is close!", true);
       sounds.alarm.play();
       return;
     }
     dispatch.send(stage().waves[wave].russian, stage().waves[wave].english, wave > 0, true);
     if (wave > 0)
       hull = min(FULL_HULL, hull + settings.challenge().waveRepair);
     coming = max(1.f, round(stage().waves[wave].asteroids * density));
     comingMinions.clear();
     for (int kind = 0; kind < MINION_KINDS; kind++)
       for (int i = round(stage().waves[wave].minions[kind] * settings.challenge().asteroids); i > 0; i--)
         comingMinions.push_back(MinionKind(kind));
     sinceMinion.restart();
     for (int i = (coming + 1) / 2; i > 0; i--)
       launchAsteroid();
   }

   // Kolejna duza asteroida fali. Pierwsza fala czeka na planszy, nastepne wlatuja z brzegu
   void launchAsteroid()
   {
     coming--;
     const int height = GROUND > 0 ? GROUND - 150 : H;
     if (card > 0) // na poczatku misji, ale z dala od statku
     {
       addAsteroid(true, fmod(ship->x + randomBetween(250, W - 250), W), rand() % height);
       return;
     }
     // Lewy brzeg laczy sie z prawym, a gorny z dolnym
     bool nearSide = ship->x < 200 || ship->x > W - 200;
     if (nearSide)
       addAsteroid(true, rand() % int(W), 0);
     else
       addAsteroid(true, 0, rand() % height);
   }

   asteroid *addAsteroid(bool large, float x, float y)
   {
     // Kamien siega ok. 80-90% tekstury, stad 2.4 promienia
     int radius = large ? LARGE_RADIUS : SMALL_RADIUS;
     Animation rock((stage().where == SHIP ? art.scrap : art.rocks)[rand() % 3].texture, radius * 2.4f);
     asteroid *a = new asteroid();
     a->settings(rock, x, y, rand() % 360, radius);
     float speed = stage().waves[min(wave, WAVE_COUNT - 1)].speed * settings.challenge().rocks;
     a->dx *= speed;
     a->dy *= speed;
     entities.push_back(a);
     return a;
   }

   minion *addMinion(MinionKind kind, float x, float y)
   {
     minion *m = new minion(kind, art.minions[kind].texture, x, y, ship);
     entities.push_back(m);
     return m;
   }

   int count(const string &name) const
   {
     return count_if(entities.begin(), entities.end(), [&](Entity *e) { return e->name == name && e->life; });
   }

   void update()
   {
     flight += ((bossHere() ? 0 : FLIGHT_SPEED) - flight) * 0.02f; // przed bossem statek zwalnia
     way += flight;
     // «Форсаж»: wrogowie ruszaja sie co trzecia klatke
     const bool slowed = active(AFTERBURN) && ++slowFrame % 3 != 0;
     ship->ghosts = active(AFTERBURN);
     steer();
     collide();
     bump();
     updateRockets();
     if (active(SHIELD))
       reflectBolts();
     if (active(SPUTNIKS))
       updateSputniks();
     if (!slowed)
     {
       if (fighting() && !bossHere())
         updateWave();
       updateMinions();
       if (bossHere())
         moveBoss();
     }
     if (bossHere())
       fightBoss();
     finish();

     for (auto i = entities.begin(); i != entities.end();)
     {
       Entity *e = *i;
       if (!slowed || !isEnemy(e))
         e->update();
       if (!e->life)
       {
         if (e->name == "bullet" && static_cast<bullet *>(e)->faded)
           pops.add(e->x, e->y, static_cast<bullet *>(e)->size);
         i = entities.erase(i);
         delete e;
       }
       else
         i++;
     }
     explosions.update();
     pops.update();
     shake.update();
   }

   void steer()
   {
     bool active = window.hasFocus() && fighting();
     if (active && Mouse::isButtonPressed(Mouse::Left) && sinceShot.seconds() >= who.weapon.delay)
     {
       for (int i = 0; i < who.weapon.count; i++)
       {
         const Vector2f from = muzzle();
         bullet *b = addBullet(from.x, from.y, ship->angle + (i - (who.weapon.count - 1) / 2.f) * who.weapon.spread,
                               who.weapon.power, commander, who.weapon.size);
         b->R = who.weapon.radius;
         b->speed = who.weapon.speed;
         b->left = who.weapon.range / who.weapon.speed;
         b->pierces = who.weapon.pierces;
       }
       otherBarrel = !otherBarrel;
       fire.setPitch(who.weapon.pitch * randomBetween(0.94f, 1.06f));
       fire.play();
       sinceShot.restart();
     }
     if (active && Keyboard::isKeyPressed(Keyboard::D)) ship->angle += 3;
     if (active && Keyboard::isKeyPressed(Keyboard::A)) ship->angle -= 3;
     ship->thrust = active && Keyboard::isKeyPressed(Keyboard::W);
   }

   // Miejsce, z ktorego wyleci nastepny pocisk
   Vector2f muzzle() const
   {
     Transform place;
     place.translate(ship->x, ship->y).rotate(ship->angle);
     return place.transformPoint(NOSE, who.weapon.barrels * (otherBarrel ? 1 : -1));
   }

   bullet *addBullet(float x, float y, float direction, float power, int look, float size) // direction w stopniach
   {
     Animation none;
     bullet *b = new bullet();
     b->settings(none, x, y, direction, 4);
     b->power = power;
     b->look = look;
     b->size = size;
     entities.push_back(b);
     return b;
   }

   static bool isEnemy(const Entity *e) { return e->name == "asteroid" || e->name == "minion" || e->name == "bolt"; }

   // Kierunek w stopniach do bossa albo najblizszego wroga; false, gdy nie ma do kogo strzelac
   bool aimFrom(float x, float y, float &direction) const
   {
     float best = 1e9, toX = 0, toY = 0;
     auto consider = [&](float targetX, float targetY)
     {
       const float distance = hypot(targetX - x, targetY - y);
       if (distance >= best)
         return;
       best = distance;
       toX = targetX;
       toY = targetY;
     };
     if (bossHere() && boss->vulnerable())
       consider(boss->x, boss->y);
     else
       for (auto e : entities)
         if (e->life && (e->name == "asteroid" || e->name == "minion"))
           consider(e->x + e->dx * 10, e->y + e->dy * 10);
     direction = atan2(toY - y, toX - x) / DEGTORAD;
     return best < 1e9;
   }

   void reflectBolts()
   {
     vector<Entity *> caught; // osobno, bo odbicie dopisuje pocisk do entities
     for (auto e : entities)
       if (e->name == "bolt" && e->life && hypot(e->x - ship->x, e->y - ship->y) < SHIELD_RADIUS + e->R)
         caught.push_back(e);
     for (Entity *e : caught)
     {
       float direction;
       if (!aimFrom(e->x, e->y, direction))
         direction = atan2(-e->dy, -e->dx) / DEGTORAD;
       e->life = false;
       addBullet(e->x, e->y, direction, REFLECTED_POWER, commander, 0.35f);
       explosions.add(e->x, e->y, 0.3f, SCRAP);
       bangSmall.play();
     }
   }

   Vector2f sputnikPlace(int number) const
   {
     const float a = now * 3 + number * 3.14159265f;
     return Vector2f(ship->x + cos(a) * SPUTNIK_DISTANCE, ship->y + sin(a) * SPUTNIK_DISTANCE);
   }

   // Satelity strzelaja na zmiane i zaslaniaja statek przed pociskami
   void updateSputniks()
   {
     for (int i = 0; i < 2; i++)
     {
       const Vector2f spot = sputnikPlace(i);
       for (auto e : entities)
         if (e->name == "bolt" && e->life && hypot(e->x - spot.x, e->y - spot.y) < 26)
         {
           e->life = false;
           explosions.add(e->x, e->y, 0.2f, SCRAP);
         }
     }
     if (sinceSputnik.seconds() < SPUTNIK_DELAY)
       return;
     sinceSputnik.restart();
     sputnikTurn = !sputnikTurn;
     const Vector2f spot = sputnikPlace(sputnikTurn);
     float direction;
     if (!aimFrom(spot.x, spot.y, direction))
       return;
     addBullet(spot.x, spot.y, direction, 1, commander, 0.3f);
     fire.play();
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
           bullet *shot = static_cast<bullet *>(b);
           if (!shot->strike(a))
             continue;
           pops.add(shot->x, shot->y, shot->size * POP);
           addCharge(HIT_CHARGE * min(1.f, shot->power));
           a->wounds += shot->power;
           if (a->R < LARGE_RADIUS || a->wounds >= ROCK_TOUGHNESS)
             breakAsteroid(a);
         }
         if (a->name == "minion" && b->name == "bullet")
         {
           bullet *shot = static_cast<bullet *>(b);
           if (!shot->strike(a))
             continue;
           pops.add(shot->x, shot->y, shot->size * POP);
           addCharge(HIT_CHARGE * min(1.f, shot->power));
           hurtMinion(static_cast<minion *>(a), shot->power);
         }
         if (a->name == "player" && isEnemy(b) && (ramming() || active(SHIELD)))
         {
           if (b->name == "bolt")
             b->life = false;
           else
             smash(b);
         }
         if (a->name != "player" || !b->life || !vulnerable())
           continue;
         if (b->name == "asteroid")
         {
           b->life = false;
           explosions.add(b->x, b->y, b->R / LARGE_RADIUS, STONE);
           damage(b->R == LARGE_RADIUS ? LARGE_DAMAGE : SMALL_DAMAGE);
         }
         else if (b->name == "minion" || b->name == "bolt")
         {
           b->life = false;
           bool small = b->name == "bolt";
           explosions.add(b->x, b->y, small ? 0.4f : 1, small ? SCRAP : METAL);
           damage(small ? BOLT_DAMAGE : MINION_DAMAGE);
         }
       }
   }

   void hurtMinion(minion *m, float power)
   {
     m->hurt(power);
     bangSmall.play();
     if (m->health > 0)
       return;
     m->life = false;
     stopTime(0.05f);
     explosions.add(m->x, m->y, 0.9f, METAL);
     kills++;
     addScore(MINION_TYPES[m->kind].points);
   }

   void updateRockets()
   {
     if (rocketsLeft > 0 && fighting() && ++rocketFrame % 3 == 0)
     {
       int side = rocketsLeft % 2 ? 1 : -1; // na przemian z obu burt
       rocketsLeft--;
       entities.push_back(new rocket(art.ship.texture, ship->x, ship->y, ship->angle + side * randomBetween(35, 110)));
       shake.hit(4);
     }

     vector<Entity *> rockets, targets;
     for (auto e : entities)
     {
       if (e->name == "rocket" && e->life)
         rockets.push_back(e);
       if ((e->name == "asteroid" || e->name == "minion") && e->life)
         targets.push_back(e);
     }
     vector<bool> taken(targets.size());
     for (Entity *r : rockets)
     {
       explosions.spark(r->x - r->dx * 2, r->y - r->dy * 2);
       // Najblizszy wolny cel; gdy wolnych brak, najblizszy w ogole. Boss starczy dla wszystkich
       int best = -1;
       float bestDistance = 1e9;
       for (size_t i = 0; i < targets.size(); i++)
       {
         float distance = hypot(targets[i]->x - r->x, targets[i]->y - r->y) + (taken[i] ? 3000 : 0);
         if (targets[i]->life && distance < bestDistance)
         {
           best = i;
           bestDistance = distance;
         }
       }
       if (bossHere() && boss->vulnerable() && hypot(boss->x - r->x, boss->y - r->y) < bestDistance)
         static_cast<rocket *>(r)->steer(boss->x, boss->y);
       else if (best >= 0)
       {
         taken[best] = true;
         static_cast<rocket *>(r)->steer(targets[best]->x, targets[best]->y);
       }

       for (Entity *enemy : targets)
         if (r->life && enemy->life && isCollide(r, enemy))
         {
           r->life = false;
           smash(enemy);
         }
       if (r->life && bossHere() && boss->vulnerable() && boss->touches(r->x, r->y, 0))
       {
         r->life = false;
         explosions.add(r->x, r->y, 0.9f, METAL);
         bangLarge.play();
         shake.hit(7);
         hitBoss(ROCKET_BOSS_HITS);
       }
     }
   }

   // Rakieta albo taran niszczy cel od razu, a duza asteroida nie rozpada sie na male
   void smash(Entity *enemy)
   {
     shake.hit(7);
     if (enemy->name == "minion")
     {
       minion *m = static_cast<minion *>(enemy);
       hurtMinion(m, m->health);
       return;
     }
     enemy->life = false;
     explosions.add(enemy->x, enemy->y, 1.2f, STONE);
     bangLarge.play();
     kills++;
     addScore(10);
   }

   void hitBoss(float power)
   {
     if (!boss->vulnerable())
       return;
     for (bossWounds += power; bossWounds >= 1 && fighting() && boss->hit(); bossWounds--)
     {
       addScore(10);
       if (boss->move == Boss::Changing)
         changeAct();
       if (!boss->alive())
         defeatBoss();
     }
   }

   void shoot(float x, float y, float direction, float speed)
   {
     entities.push_back(new bolt(art.bolt.texture, x, y, direction, speed * settings.challenge().bolts));
   }

   // Strzaly zwiadowcow i wybuchy min
   void updateMinions()
   {
     if (!fighting())
       return;
     vector<minion *> acting; // osobno, bo strzal dopisuje pocisk do entities
     for (auto e : entities)
       if (e->name == "minion" && e->life)
         acting.push_back(static_cast<minion *>(e));
     for (minion *m : acting)
     {
       if (m->lands)
         shake.hit(4);
       if (m->fires)
       {
         m->fires = false;
         shoot(m->x, m->y, m->aim, 4.2f);
         sounds.radio.play();
       }
       if (m->explodes)
       {
         m->life = false;
         explosions.add(m->x, m->y, 1.3f, METAL);
         bangLarge.play();
         for (int i = 0; i < 8; i++)
           shoot(m->x, m->y, i * 6.2831853f / 8, 3.6f);
       }
     }
   }

   void breakAsteroid(Entity *rock)
   {
     rock->life = false;
     explosions.add(rock->x, rock->y, rock->R / LARGE_RADIUS, STONE);
     kills++;
     addScore(10);
     if (rock->R == LARGE_RADIUS)
     {
       bangLarge.play();
       stopTime(0.03f);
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
     bool praised = score / PRAISE_EVERY != (score + points) / PRAISE_EVERY;
     score += points;
     if (bossHere() || !praised)
       return;
     const char *praise[][2] = {
         {"ОТЛИЧНАЯ РАБОТА, СОЮЗ!", "Excellent work, Soyuz!"},
         {"ТАК ДЕРЖАТЬ!", "Keep it up!"},
         {"МОСКВА ГОРДИТСЯ ВАМИ!", "Moscow is proud of you!"},
     };
     auto &words = praise[(score / PRAISE_EVERY - 1) % 3];
     dispatch.send(words[0], words[1]);
   }

   bool vulnerable() const
   {
     return fighting() && sinceHit.seconds() >= SHIELD_TIME && sinceDash.seconds() >= DASH_SHIELD && !active(SHIELD);
   }

   void damage(int percent)
   {
     bangLarge.play();
     shake.hit(percent > SMALL_DAMAGE ? 12 : 6);
     stopTime(percent > SMALL_DAMAGE ? 0.12f : 0.07f);
     loseHull(round((percent + settings.challenge().damage) * who.harm), "КОРПУС ПОВРЕЖДЁН!", "Hull damaged!");
     sinceHit.restart();
   }

   // Ksiezyc i sciany statku obcych tez rania, ale nie daja potem nietykalnosci
   void bump()
   {
     const bool sky = ship->bumped < 0 && CEILING == 0; // nad Ksiezycem nie ma w co uderzyc
     if (!ship->bumped || sky || !vulnerable() || sinceBump.seconds() < BUMP_DELAY)
       return;
     sinceBump.restart();
     bangSmall.play();
     shake.hit(5);
     explosions.add(ship->x, ship->y + ship->bumped * ship->R, 0.3f, stage().where == MOON ? STONE : METAL);
     if (stage().where == MOON)
       loseHull(BUMP_DAMAGE, "ОСТОРОЖНО, ГРУНТ!", "Watch out for the ground!");
     else
       loseHull(BUMP_DAMAGE, "ОСТОРОЖНО, СТЕНЫ!", "Watch out for the walls!");
   }

   void loseHull(int percent, const char *russian, const char *english)
   {
     hull = max(0, hull - percent);
     hits++;
     if (lost())
     {
       stopTime(0.3f);
       explosions.add(ship->x, ship->y, 3, METAL);
       shake.hit(ScreenShake::MAX_SHAKE);
       dispatch.send("СВЯЗЬ ПОТЕРЯНА...", "Contact lost...", true);
       sounds.alarm.stop();
       sounds.music.calm(5);
     }
     else if (hull <= CRITICAL_HULL)
     {
       dispatch.send("КРИТИЧЕСКОЕ ПОВРЕЖДЕНИЕ!", "Critical damage!", true);
       sounds.alarm.play();
     }
     else
       dispatch.send(russian, english, true);
   }

   void updateWave()
   {
     if (mission == 0 && !hinted && now > 6)
     {
       dispatch.send("ПРОБЕЛ - УКЛОНЕНИЕ!", "Space: dodge. With A or D: dodge sideways", false, true);
       hinted = true;
     }
     int left = count("asteroid"), minions = count("minion");
     if (!comingMinions.empty() && minions < settings.challenge().maxMinions && sinceMinion.seconds() > settings.challenge().minionEvery)
     {
       int i = rand() % comingMinions.size();
       bool fromLeft = ship->x > W / 2; // z dalszego brzegu
       float x = fromLeft ? -55 : W + 55, y = randomBetween(140, H - 140);
       if (comingMinions[i] == KNIGHT)
         y = GROUND - 58;
       if (comingMinions[i] == BUNKER) // wyrasta z gruntu po drugiej stronie planszy
       {
         x = fmod(ship->x + W * randomBetween(0.35f, 0.65f), W);
         y = GROUND + 45;
       }
       if (comingMinions[i] == EYE)
       {
         x = fmod(ship->x + W * randomBetween(0.3f, 0.7f), W);
         y = CEILING - 45;
       }
       addMinion(comingMinions[i], x, y);
       comingMinions.erase(comingMinions.begin() + i);
       sinceMinion.restart();
     }
     if (coming > 0 && (left < 2 || rand() % int(WAVE_SPAWN / density) == 0))
       launchAsteroid();
     else if (coming == 0 && left + minions == 0 && comingMinions.empty() && !waveOver)
     {
       waveOver = true;
       sinceWave.restart();
     }
     if (waveOver && sinceWave.seconds() > WAVE_BREAK)
       startWave(wave + 1);
   }

   void moveBoss()
   {
     if (boss->update(ship->x, ship->y, count("minion")) && fighting())
       announce();
     boss->harass(ship->x, ship->y);
     if (fighting())
       for (const Boss::Order &order : boss->orders)
         obey(order);

     if (boss->slams)
     {
       shake.hit(14);
       bangLarge.play();
       for (int side : {-1, 1})
         explosions.add(boss->x + side * 90, GROUND - 8, 0.9f, STONE);
     }

     bool burning = boss->move == Boss::Falling || boss->move == Boss::Changing;
     if (burning && !lost() && rand() % 9 == 0)
     {
       explosions.add(boss->x + randomBetween(-120, 120), boss->y + randomBetween(-45, 45), randomBetween(0.6f, 1.6f), METAL);
       shake.hit(8);
       bangLarge.play();
     }
   }

   // Trafienia w bossa i ciosy od niego
   void fightBoss()
   {
     for (auto e : entities)
     {
       if (e->name != "bullet" || !e->life || !boss->touches(e->x, e->y, 0))
         continue;
       e->life = false;
       pops.add(e->x, e->y, static_cast<bullet *>(e)->size * POP);
       bangSmall.play();
       if (fighting() && boss->vulnerable())
         addCharge(BOSS_CHARGE * static_cast<bullet *>(e)->power);
       hitBoss(static_cast<bullet *>(e)->power);
     }

     if (ramming() && !rammedBoss && boss->vulnerable() && boss->touches(ship->x, ship->y, PLAYER_RADIUS))
     {
       rammedBoss = true;
       explosions.add(ship->x, ship->y, 0.9f, SCRAP);
       bangLarge.play();
       shake.hit(8);
       hitBoss(RAM_POWER);
     }

     if (vulnerable() && boss->touches(ship->x, ship->y, PLAYER_RADIUS * 0.6f))
       damage(LARGE_DAMAGE);
     else if (vulnerable() && boss->beamHits(ship->x, ship->y, PLAYER_RADIUS * 0.5f))
       damage(BEAM_DAMAGE);
   }

   // Dzwiek zapowiadajacy ruch bossa
   void announce()
   {
     if (boss->move == Boss::Beam || boss->move == Boss::Sweep || boss->move == Boss::Ring || boss->move == Boss::Spiral)
       sounds.saucer.play();
     if (boss->move == Boss::Charge || boss->move == Boss::Spin || boss->move == Boss::Lanes || boss->move == Boss::Comet)
       sounds.alarm.play();
     if (boss->move == Boss::Volley || boss->move == Boss::Call || boss->move == Boss::Rocks || boss->move == Boss::Stomp)
       sounds.count.play();
   }

   void obey(const Boss::Order &order)
   {
     if (order.kind == Boss::Order::Bolt)
     {
       shoot(order.x, order.y, order.direction, order.speed);
       if (sounds.hit.getStatus() != Sound::Playing)
         sounds.hit.play();
     }
     if (order.kind == Boss::Order::Rock)
     {
       asteroid *a = addAsteroid(false, order.x + cos(order.direction) * 100, order.y + sin(order.direction) * 60);
       a->dx = cos(order.direction) * order.speed;
       a->dy = sin(order.direction) * order.speed;
     }
     const pair<Boss::Order::Kind, MinionKind> helpers[] = {
         {Boss::Order::Scout, SCOUT}, {Boss::Order::Hunter, HUNTER}, {Boss::Order::Knight, KNIGHT},
         {Boss::Order::Motor, MOTOR}, {Boss::Order::Propeller, PROPELLER}};
     for (auto &helper : helpers)
       if (order.kind == helper.first)
         addMinion(helper.second, order.x, order.y);
   }

   // Miedzy aktami plansza sie czysci, zeby gracz mial chwile oddechu
   void changeAct()
   {
     clearEnemies();
     hull = min(FULL_HULL, hull + settings.challenge().actRepair);
     stopTime(0.25f);
     shake.hit(ScreenShake::MAX_SHAKE);
     sounds.saucer.stop();
     sounds.hit.play();
     Boss::Words words = boss->changeWords();
     dispatch.send(words.russian, words.english, true);
   }

   void clearEnemies()
   {
     for (auto e : entities)
       if (e->name == "asteroid" || e->name == "minion" || e->name == "bolt")
       {
         e->life = false;
         explosions.add(e->x, e->y, e->name == "bolt" ? 0.2f : e->R / LARGE_RADIUS, STONE);
       }
   }

   void defeatBoss()
   {
     score += BOSS_BONUS;
     won = lastMission();
     if (!won)
       unlockMission(mission + 2, MISSION_COUNT); // numery w pliku licza sie od 1
     stopTime(0.35f); // ostatni strzal: stop-klatka, potem zwolnione tempo
     slow = 1.6f;
     shake.hit(ScreenShake::MAX_SHAKE);
     explosions.add(boss->x, boss->y, 3, METAL);
     sounds.music.calm(won ? 6 : 3); // cisza dla wybuchu i fanfary
     sounds.alarm.stop();
     sounds.saucer.stop();
     dispatch.send(stage().russianEnd, stage().englishEnd, false, true);
     clearEnemies();
   }

   // Zapis wyniku i dzwieki zakonczenia; przy wygranej najpierw spada statek obcych
   void readNewspaper()
   {
     if (!settings.story())
       return;
     for (Sound *sound : {&sounds.alarm, &sounds.saucer, &sounds.salvo})
       sound->stop();
     MissionReport report;
     report.mission = mission;
     report.commander = commander;
     report.score = score - startScore;
     report.total = score;
     report.hull = hull;
     report.hits = hits;
     report.kills = kills;
     report.attempts = attempts;
     report.seconds = now - startTime;
     showNewspaper(window, font, sounds, film, art, report);
   }

   // Wynik jest juz zapisany, wiec zamkniecie okna w trakcie niczego nie gubi
   void playEnding()
   {
     if (!settings.story())
       return;
     readNewspaper();
     sounds.music.battle(ENDING_SONG);
     sounds.projector.play();
     playStory(window, font, sounds, film, art, ENDING);
     sounds.projector.stop();
     sounds.music.calm(6); // cisza dla wybuchu i fanfary
   }
   void finish()
   {
     if (fighting() && boss->move == Boss::Gone)
     {
       readNewspaper();
       playIntro(window, font, sounds, film, art, mission + 1, settings.story());
       attempts = 1;
       startMission(mission + 1);
     }
     if (!ended && (lost() || boss->move == Boss::Gone))
     {
       place = saveScore(score, savedScore, commander + 1);
       if (place > 0)
         savedScore = score;
       ended = true;
       if (won)
         playEnding();
       sinceEnd.restart();
     }
     if (!ended)
       return;
     if (won && !blasted)
     {
       bangLarge.play();
       sounds.hit.play();
       blasted = true;
     }
     if (!sounded && sinceEnd.seconds() >= (won ? VICTORY_BLAST : GAME_OVER_CUT))
     {
       bangLarge.play();
       (won ? sounds.fanfare : sounds.bell).play();
       sounded = true;
     }
   }

   void draw()
   {
     const View shaken = settings.shake() && !paused ? shake.apply(board) : board;
     window.clear(DARK_RED); // pasy po bokach planszy
     if (!won || !sounded) // po wybuchu cala plansze zajmuje plakat
       drawBoard(shaken);
     if (won && ended)
     {
       window.setView(board);
       drawVictory(window, font, art, score, place, boss->x, sinceEnd.seconds());
     }
     if (card > 0 && !lost())
     {
       window.setView(board);
       drawMissionCard(window, font, art, mission + 1, stage().where, stage().place, stage().russian, stage().english, CARD_LENGTH - card);
     }
     if (paused)
       drawPause(window, font, pauseItem);
     window.setView(board);
     sounds.music.draw(window);
     film.drawPrint(window);
   }

   void drawBoard(const View &shaken)
   {
     window.setView(shaken);
     drawPlace(window, art, stage().where, ScreenShake::MAX_SHAKE, now, way);
     if (active(AFTERBURN)) // swiat stygnie, statek pedzi
       drawPolygon(window, {{-30, -30}, {W + 30, -30}, {W + 30, H + 30.f}, {-30, H + 30.f}}, Color(20, 50, 90, min(1.f, attackLeft() * 3) * 120));
     window.setView(board);
     // Pod obiektami, zeby ich nie zaslanial
     drawHud(window, font, score, hull, hull <= CRITICAL_HULL);
     const bool attacking = attackLeft() > 0;
     drawCharge(window, font, art.commanders, commander, attacking ? attackLeft() / who.attackSeconds : charge / FULL_CHARGE, attacking, now);
     if (bossHere())
       drawBossHealth(window, font, boss->name(), float(boss->health) / boss->maxHealth, boss->acts);
     else
       drawWave(window, font, wave + 1, WAVE_COUNT);
     dispatch.draw(window, font, art.crew, art.pilots);

     window.setView(shaken);
     if (bossHere())
     {
       boss->draw(window, art);
       boss->drawHarass(window);
     }
     // Statek miga, dopoki jest nietykalny
     int shieldMs = sinceHit.seconds() * 1000;
     bool shipVisible = !lost() && (won || shieldMs >= SHIELD_TIME * 1000 || shieldMs / 150 % 2 == 0);
     if (shipVisible && ship->thrust)
       drawFlame(window, art.fire, ship->x, ship->y, ship->angle);
     if (!lost())
       drawDash();
     if (active(SHIELD))
       drawShield(window, ship->x, ship->y, SHIELD_RADIUS, attackLeft(), now);
     for (int i = 0; i < 2 && active(SPUTNIKS); i++)
       art.sputnik.drawMiddle(window, sputnikPlace(i).x, sputnikPlace(i).y, 0.24f, sin(now * 5 + i) * 12);
     for (auto e : entities)
     {
       if (e->name == "rocket")
         drawFlame(window, art.fire, e->x, e->y, e->angle, 0.5f);
       if (e->name == "bullet")
       {
         const bullet *b = static_cast<bullet *>(e);
         drawShot(window, art.shots, b->look, b->x, b->y, b->angle, b->size, b->age, b->left);
       }
       else if (e != ship || shipVisible)
         e->draw(window);
     }
     drawMuzzleFlash();
     pops.draw(window, art.shots);
     explosions.draw(window, art.effects);
     window.setView(board);
     if (titleShown)
       drawSuperTitle(window, font, who.attackName, 1 - max(0.f, freeze) / SUPER_TITLE);
     if (lost())
       drawGameOver(window, font, art, score, place, overItem, sinceEnd.seconds());
   }

   void drawMuzzleFlash()
   {
     const float t = sinceShot.seconds() / FLASH_TIME;
     if (t >= 1 || !fighting() || now < FLASH_TIME)
       return;
     Transform place;
     place.translate(ship->x, ship->y).rotate(ship->angle);
     const Vector2f spot = place.transformPoint(NOSE, who.weapon.barrels * (otherBarrel ? -1 : 1));
     drawFrame(window, art.shots.flash, t * 4, spot.x, spot.y, ship->angle, who.weapon.size, who.weapon.size);
   }

   // Smuga po uniku i luk, ktory zapelnia sie przed nastepnym
   void drawDash()
   {
     for (size_t i = 0; i < ship->trail.size(); i++)
     {
       Sprite ghost = ship->anim.sprite;
       ghost.setPosition(ship->trail[i].x, ship->trail[i].y);
       ghost.setRotation(ship->trail[i].z + 90);
       ghost.setColor(Color(GOLD.r, GOLD.g, GOLD.b, 150 * (i + 1) / ship->trail.size()));
       window.draw(ghost);
     }
     if (fighting() && sinceDash.seconds() < who.dashDelay)
       drawDashRing(window, ship->x, ship->y, sinceDash.seconds() / who.dashDelay);
   }

   RenderWindow &window;
   Sounds &sounds;
   const Settings &settings;
   const int commander;
   const Commander &who;
   const View board;
   const float density; // ile razy wiecej asteroid niz na zwyklej planszy

   BoardArt art;
   const Film film;
   Font font;
   SoundBuffer fireBuffer, bangLargeBuffer, bangSmallBuffer;
   Sound fire, bangLarge, bangSmall;

   float now = 0; // sekundy gry bez pauz
   Dispatch dispatch;
   Stopwatch sinceShot, sinceHit, sinceWave, sinceMinion, sinceEnd, sinceDash, sinceSputnik, sinceBump;

   list<Entity *> entities;
   player *ship = nullptr;
   unique_ptr<Boss> boss;
   Explosions explosions;
   Pops pops;
   bool otherBarrel = false;
   ScreenShake shake;

   int score = 0, hull = FULL_HULL, place = 0;
   float charge = 0;    // ladunek superataku
   float attackEnd = 0; // do tej chwili gry trwa superatak
   int rocketsLeft = 0, rocketFrame = 0;
   bool sputnikTurn = false;
   float bossWounds = 0;    // slabe trafienia, ktore jeszcze nie zlozyly sie na cale
   bool rammedBoss = false; // taran rani bossa raz na unik
   float freeze = 0, slow = 0; // ile jeszcze sekund gra stoi, a potem zwalnia
   int slowFrame = 0;
   bool titleShown = false, hinted = false;
   int hits = 0, kills = 0, attempts = 1; // do gazety po misji
   float startTime = 0;
   int mission = 0, startScore = 0; // stan z poczatku misji, do powtorki
   float startCharge = 0;
   struct Checkpoint // stan na poczatku walki z bossem
   {
     int score, hits, kills;
     float charge, seconds;
   } checkpoint = {};
   float way = 0, flight = 0; // droga i predkosc lotu w glab statku obcych
   int savedScore = 0; // najlepszy wynik tej gry, ktory juz jest w tablicy
   float card = 0; // sekundy, przez ktore plansza misji zaslania gre
   int wave = 0, coming = 0; // coming: asteroidy fali, ktore jeszcze nie wlecialy
   vector<MinionKind> comingMinions;
   bool waveOver = false;
   bool playing = true, paused = false;
   int pauseItem = 0, overItem = 0;
   bool won = false, ended = false, blasted = false, sounded = false;
};
