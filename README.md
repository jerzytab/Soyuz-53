# Soyuz-53 · СОЮЗ-53

A space shooter made of Soviet posters. Written in C++ with SFML, first as a school project, then revived years later.

![Intro: the story told with animated posters](docs/intro.gif)

**[▶ Watch the intro with sound](docs/intro.mp4)** (37 s)

## Story

In the year of our Lord 1953 the Star of Bethlehem flew over Moscow! 50 years later the mysterious star turned out to be an alien ship. Soviet scientists calculated that it would return in 2053. The Soyuz-53 mission was planned for that year, to follow the spacecraft. Will the crew survive in an unknown place? We shall see...

## Game

![Gameplay: fights on the Moon, in orbit and inside the alien ship](docs/game.gif)

- Three missions: the Moon, the orbit of the Earth, and the inside of the alien ship. Each has three waves, bigger and faster every time, and a boss at the end.
- On the Moon the ground is solid and gravity pulls the ship down gently. Every bump into it costs 5% of the hull. Knights jump at you, the tsar's head drops bullets from above, and bunkers fire from the ground.
- The Moon belongs to the Lunar Tsar on a three-headed camel. It spits and jumps, then catches fire and gallops across the whole board, and at last turns into a night ghost: the Star of Bethlehem lifts it up and fights for it.
- Every asteroid is worth 10 points, and large ones break into two small ones.
- In orbit alien helpers join the waves: scouts shoot at you, masks hunt you, and mines burst into shards when you come close. Shoot a mine from afar.
- Then the alien ship from 1953 arrives. The fight has three acts with different attacks: aimed beams, volleys, ramming, called helpers, rings of bullets and a beam that sweeps the whole board. Red areas and glowing lights warn you before each blow. For the ramming it turns red and grows wedges, and in the last act its dome falls off and the ship shows its face.
- Shot down is not beaten: you fly inside the saucer. Walls close the board from above and below and also take 5% per bump, engines ram you, propellers bounce off the floor and the ceiling, and eyes on the ceiling fire at you.
- The last boss is the heart of the ship, a star of five engines. It spins them like a windmill, sends them flying across the board and sweeps it with two beams. Its fight has four acts: the engines glow red-hot, the shield cracks and the burning Star of Bethlehem comes out, and at last the star shows its own face, turns three beams and flies across the board like a comet.
- Beat it and you see how humanity won the war: an animated ending in four scenes made of wartime posters, with a waving banner of victory.
- Each boss is worth 500 extra points.
- The ship starts with 100% hull. On normal difficulty a large asteroid or hitting a boss takes 38%, a small asteroid, a helper or the beam 28%, and a bullet 23%, so three to five mistakes end the flight. At 0% the game is over, but you can try again: if a boss shot you down, you go straight back to it, with the score and the super attack charge you had at the start of the fight. Otherwise the mission starts over.
- After each won mission the front page of *Pravda* spins onto the screen, with your score and a photo of the battle. The headline, the article and the stamp depend on how well you did.
- Every mission has its own animated story before it. Each one plays once per launch, Enter jumps to the next scene and Esc skips the rest.
- Play opens the mission list, and then the choice of a commander. At first only the Moon is open. Beating a boss unlocks the next mission for good.
- Normal is meant to be hard: bosses hardly rest, and they fire at you in the middle of their other attacks. Green light shows where the next shot comes from. Easy is calmer, and hard is for those who beat normal.
- On normal the crew repairs 15% after each wave and after each act of a boss. On easy it is 25% each time, and on hard nothing. The whole hull is repaired before each boss and each mission.
- Dodge with a short dash. Nothing can hurt the ship during it, and the ring around the ship shows when the next one is ready.
- After the mission you choose a commander. Each one has a different shot, ship and super attack, which accurate shots charge. The stronger the shot, the shorter its range:

| Commander | Shot | Ship | Super attack |
| --- | --- | --- | --- |
| **СОКОЛ** (Falcon) | Red wedge: medium power, medium range | No weak spots, takes 15% less damage | *Katyusha*: 12 homing rockets |
| **МОЛНИЯ** (Lightning) | Swarm of planes: rapid and weak, crosses the whole board | Dodges twice as often and rams enemies with the dodge, takes 25% more damage | *Afterburner*: everything else slows down for 4 seconds |
| **БРОНЯ** (Armour) | Heavy shell: the strongest, goes through enemies, shortest range | Takes a third less damage, but is slow | *Shield*: sends bullets back at the enemy for 5 seconds |
| **ИСКРА** (Spark) | Fan of three flames: strong, short range | Takes 20% less damage, because it has to get close | *Sputnik*: two satellites fire for 8 seconds |

- Mission control (ЦУП) reports on the radio when you do well, and when you do not.
- Songs from the era play one after another in random order. Each boss has its own: *Whirlwinds of Danger* on the Moon, *March of the Enthusiasts* in orbit and *The Sacred War* in the last fight.
- The 10 best scores are kept, with the commander who earned them, in `leaderboard_score.txt` next to the game, and unlocked missions in `progress.txt`. One game takes one place on the list, however many times you try a mission again.

Captions are in Russian with English subtitles.

| Choosing a commander |
| --- |
| ![Posters of the four commanders](docs/commanders.jpg) |

| СОКОЛ | МОЛНИЯ |
| --- | --- |
| ![Red wedges](docs/shot-sokol.jpg) | ![Red planes](docs/shot-molniya.jpg) |

| БРОНЯ | ИСКРА |
| --- | --- |
| ![A black shell with a red star](docs/shot-bronya.jpg) | ![A fan of flames](docs/shot-iskra.jpg) |

| The Moon | Earth orbit | Inside the alien ship |
| --- | --- | --- |
| ![Katyusha rockets hit a knight, a bunker and the tsar's head on the Moon](docs/moon.jpg) | ![Rockets chase asteroids, scouts and a mine](docs/orbit.jpg) | ![An engine, a propeller and an eye attack inside the ship](docs/ship.jpg) |

Every boss changes after each act:

| Lunar Tsar, act 1 | Act 2 | Act 3 |
| --- | --- | --- |
| ![The camel riders land and throw bullets around](docs/tsar-1.jpg) | ![The burning camel stomps the ground](docs/tsar-2.jpg) | ![The night ghost with a star above it](docs/tsar-3.jpg) |

| Alien ship, act 1 | Act 2 | Act 3 |
| --- | --- | --- |
| ![The saucer fires its beam](docs/saucer-1.jpg) | ![The red saucer with wedges and its scouts](docs/saucer-2.jpg) | ![The mask on the burnt saucer fires a ring of bullets](docs/saucer-3.jpg) |

| Heart of the Star, act 1 | Act 2 |
| --- | --- |
| ![A star of five engines against the shield](docs/star-1.jpg) | ![Red-hot engines hit by rockets](docs/star-2.jpg) |

| Act 3 | Act 4 |
| --- | --- |
| ![The burning star with three engines](docs/star-3.jpg) | ![The star with a face flies like a comet](docs/star-4.jpg) |

| Story of mission 2 | Story of mission 3 |
| --- | --- |
| ![The mask and its fleet of saucers](docs/story-orbit.jpg) | ![Engines fly together into a star](docs/story-ship.jpg) |

| Pravda after a mission |
| --- |
| ![The front page of Pravda: the saucer is down](docs/newspaper.jpg) |

| Ending: the front | Ending: the banner |
| --- | --- |
| ![Tanks and bombers go to the front](docs/ending-front.jpg) | ![A soldier raises the banner over the fallen saucer](docs/ending-banner.jpg) |

| Menu | Victory |
| --- | --- |
| ![Main menu](docs/menu.jpg) | ![Victory screen](docs/victory.jpg) |

| Missions | Leaderboard | Options | Game over |
| --- | --- | --- | --- |
| ![Choosing a mission](docs/missions.jpg) | ![Leaderboard](docs/leaderboard.jpg) | ![Options screen](docs/options.jpg) | ![Game over screen](docs/game-over.jpg) |

## Options

| Option | Values |
| --- | --- |
| Music, sound effects | 0-100% |
| Difficulty | Easy, normal or hard: how many enemies there are, how fast they and their bullets fly, how much a hit takes, what the crew repairs, and how strong and restless the bosses are |
| Intro | Show the stories, the newspaper and the ending, or go straight to the game |
| Screen shake | On or off |

Options are saved in `settings.txt` next to the game.

## Controls

| Key | In the menu | In the game |
| --- | --- | --- |
| ↑ / ↓ | Choose an option or a mission | Choose an option in the pause and after losing |
| ← / → | Change a value in the options, choose a commander | |
| Enter | Select | Next intro scene, skip the mission title, select in the pause and after losing, back to the menu after winning |
| W | | Fly forward |
| A / D | | Turn left / right |
| Left mouse button | | Shoot |
| Space | | Dodge forward, or sideways with A / D |
| E, right mouse button | | Super attack, when charged |
| Esc | Back from the leaderboard and options | Skip the intro, pause |
| P | | Pause |

## Building

Open the folder in CLion and press Run, or with CMake and a C++17 compiler:

```
cmake -S . -B build
cmake --build build
```

SFML 2.6.2 is downloaded and built automatically the first time. The game ends up in `build/` together with its assets.

## Before the revival

The original version of the game:

![The original version of the game](images/Sojuz%2053.gif)

## Music

Recordings from Wikimedia Commons, which marks them as public domain:

- [*Священная война*](https://commons.wikimedia.org/wiki/File:The_Sacred_War.ogg) (The Sacred War), 1941 song by A. Alexandrov and V. Lebedev-Kumach, performers not named
- [*Марш энтузиастов*](https://commons.wikimedia.org/wiki/File:Марш_энтузиастов.ogg) (March of the Enthusiasts) by I. Dunayevsky and A. D'Aktil, performers not named
- [*Варшавянка*](https://commons.wikimedia.org/wiki/File:Варшавянка,_Русский_хор_%22Волга%22,_акк._оркестр,_Columbia,_1928-08.ogg) (Whirlwinds of Danger), Volga Russian choir, 1928
- [*Жить стало лучше*](https://commons.wikimedia.org/wiki/File:Zhit_stalo_luchche.ogg) (Life Has Become Better), Red Army Ensemble, 1936
- [*Прощание славянки*](https://commons.wikimedia.org/wiki/File:Farewell_of_Slavianka_%28USCGB%29.ogg) (Farewell of Slavianka) by V. Agapkin, United States Coast Guard Band, 2006

`music0.ogg` comes from the original version of the game.

## Posters

The stories, the ending and the gameplay graphics are collages cut from scans of real posters. So are the explosions, debris, fire and smoke. Wikimedia Commons marks all nine as public domain:

- D. Moor, [*Рождество*](https://commons.wikimedia.org/wiki/File:1921._Рождество.jpg) (Christmas), 1921
- [*Добролёт*](https://commons.wikimedia.org/wiki/File:Добролёт._Аэрофотосъёмка._Съёмка_с_самолёта_ускоряет_землеустройство.jpg), aerial photography poster, 1925
- G. Klucis, [*Молодёжь, на самолёты*](https://commons.wikimedia.org/wiki/File:Klucis,_Молодёж,_-_на_самолеты.jpg) (Youth, to the planes), 1934
- El Lissitzky, [*Всё для фронта! Всё для победы!*](https://commons.wikimedia.org/wiki/File:Everything_for_the_Front,_USSR_WWII_propaganda_poster.jpg) (Everything for the front! Everything for victory!), 1941
- N. Avvakumov, [*Смерть немецко-фашистским захватчикам!*](https://commons.wikimedia.org/wiki/File:1945._Смерть_немецко-фашистским_захватчикам!.jpg) (Death to the German fascist invaders!), 1945
- El Lissitzky, [*Клином красным бей белых*](https://commons.wikimedia.org/wiki/File:Klinom_Krasnym_Bej_Belych.JPG) (Beat the Whites with the Red Wedge), 1920
- N. Avvakumov, [*Больше металла – больше оружия!*](https://commons.wikimedia.org/wiki/File:1941._Больше_металла_-_больше_оружия!.jpg) (More metal, more weapons!), 1941
- Unknown artist, [*Зажигательную бомбу опускай в бочку с водой*](https://commons.wikimedia.org/wiki/File:Зажигательную_бомбу_опускай_в_бочку_с_водой.jpg) (Put the incendiary bomb into a barrel of water)
- D. Moor, [*Врангель ещё жив, добей его без пощады!*](https://commons.wikimedia.org/wiki/File:1920._Врангель_еще_жив,_добей_его_без_пощады!.jpg) (Wrangel is still alive, finish him without mercy!), 1920

The countdown, the ship, the Earth and the satellite in the game and the menu come from the rocket poster (`images/backgroundMainMenu.jpg`).
