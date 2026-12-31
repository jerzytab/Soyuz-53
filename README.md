# Sojuz 53 - history
In the year of our Lord 1953 the Bethlehem whistle flew over Moscow! 50 years later, the mysterious star turned out to be an alien ship. Soviet scientists calculated that it will fly again in 2053. A Soyuz 53 mission was planned for 2053, to follow the spacecraft. Will the Soyuz crew survive in an unknown place? We shall see ...

![astronaut](https://raw.githubusercontent.com/jerzytab/Sojuz-53/main/images/player.png)

# Game
![](https://raw.githubusercontent.com/jerzytab/Sojuz-53/main/images/Sojuz%2053.gif)

# Movement
| Key | Function          |
| ------- | ------------------ |
| Arrow up | Scrolling options |
| Down arrow | Scrolling options |
| Enter | Select option |
| W | Flying straight |
| A | Left turn |
| D | Right turn |
| Left button | Shooting |
| Enter | Next intro screen, back to menu after game over |
| Esc | Skip intro, quit to menu |

The game is styled after Soviet space posters: Russian captions with English subtitles.

### Posters

The intro and the gameplay graphics are collages cut from scans of real posters. Wikimedia Commons marks all three as public domain:

- D. Moor, [*Рождество*](https://commons.wikimedia.org/wiki/File:1921._Рождество.jpg) (Christmas), 1921
- [*Добролёт*](https://commons.wikimedia.org/wiki/File:Добролёт._Аэрофотосъёмка._Съёмка_с_самолёта_ускоряет_землеустройство.jpg), aerial photography poster, 1925
- G. Klucis, [*Молодёжь, на самолёты*](https://commons.wikimedia.org/wiki/File:Klucis,_Молодёж,_-_на_самолеты.jpg) (Youth, to the planes), 1934

The countdown, the ship, the Earth and the satellite in the game and the menu come from the rocket poster (`images/backgroundMainMenu.jpg`).

Your ship starts with 100% hull. A large asteroid takes 35%, a small one 15%; at 0% the game is over. The 10 best scores are kept in `leaderboard_score.txt` next to the game.


# Building
Open the folder in CLion and press Run, or with CMake and a C++17 compiler:

```
cmake -S . -B build
cmake --build build
```

SFML 2.6.2 is downloaded and built automatically the first time. The game ends up in `build/` together with its assets.
