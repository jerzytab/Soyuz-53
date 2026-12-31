#pragma once

#include "SFML/Graphics.hpp"
#include <iostream>
#include <time.h>
#include <list>
#include <math.h>
#include <fstream>
#include <vector>

using namespace std;
using namespace sf;

// Plansza: wysokosc stala, szerokosc main() dopasowuje do proporcji monitora
const int MIN_W = 1200;
const int H = 800;
float W = MIN_W;
float GROUND = 0;  // wysokosc gruntu na planszy; 0, gdy misja jest w prozni i plansza zawija sie w pionie
float CEILING = 0; // wysokosc sufitu, gdy jest grunt
float GRAVITY = 0; // o tyle na klatke przyspiesza spadajacy statek

float DEGTORAD = 0.017453f;

// Mierzy czas gry, ktory stoi podczas pauzy; now to licznik sekund prowadzony przez gre
class Stopwatch
{
    const float &now;
    float start;

    public:
    explicit Stopwatch(const float &now) : now(now), start(now) {}
    float seconds() const { return now - start; }
    void restart() { start = now; }
};
