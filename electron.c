#include "electron.h"
#include "raymath.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

electron makeElectron(int x, int y, int charge) {
    electron e;
    Vector2 startPos = { x, y };
    e.position = startPos;
    e.velocity = Vector2Zero();
    e.acceleration = Vector2Zero();
    e.charge = charge;
    e.active = true;
    return e;
}


void updateElectron(electron* e, float electronSize) {
    e->position = Vector2Add(e->position, e->velocity);
    e->velocity = Vector2Add(e->velocity, e->acceleration);
    e->acceleration = Vector2Scale(e->acceleration, 0.99);

    if (e->position.x >= (GetScreenWidth())){
        e->position.x = 1;
    } 
    if (e->position.x <= 0) {
        e->position.x = GetScreenWidth() - electronSize;
    }
    if (e->position.y >= (GetScreenHeight())) {
        e->position.y = 1;
    }
    if (e->position.y <= 0) { 
        e->position.y = GetScreenHeight() - electronSize;
    }


    e->velocity = Vector2ClampValue(e->velocity, 0, 3);
    e->acceleration = Vector2ClampValue(e->acceleration, 0, 3);
}
