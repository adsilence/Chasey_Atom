#include "raylib.h"

#ifndef ELECTRON_H
#define ELECTRON_H
typedef struct {
    Vector2 position;
    Vector2 velocity;
    Vector2 acceleration;
    int charge; 
    bool active;
} electron;

electron makeElectron(int x, int y, int charge);

void updateElectron(electron* e, float electronSize);

#endif
