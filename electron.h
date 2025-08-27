#include "raylib.h"

#ifndef ELECTRON_H
#define ELECTRON_H
typedef struct {
    Vector2 position;
    Vector2 velocity;
    Vector2 acceleration;
    int charge; 
} electron;

electron makeElectron(int x, int y, int charge);
electron* remove_element(electron* array, int sizeOfArray, int indexToRemove);
electron* add_element(electron* array, int sizeOfArray, electron e);
void update(electron* e, float electronSize);
#endif
