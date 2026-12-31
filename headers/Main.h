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

float DEGTORAD = 0.017453f;
