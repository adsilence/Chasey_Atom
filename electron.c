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
    return e;
}

electron* remove_element(electron* array, int sizeOfArray, int indexToRemove) {
    electron* temp = malloc((sizeOfArray - 1) * sizeof(electron)); // allocate an array with a size 1 less than the current one

    if (indexToRemove != 0)
        memcpy(temp, array, indexToRemove * sizeof(electron)); // copy everything BEFORE the index

    if (indexToRemove != (sizeOfArray - 1))
        memcpy(temp+indexToRemove, array+indexToRemove+1, (sizeOfArray - indexToRemove - 1) * sizeof(electron)); // copy everything AFTER the index
          
    free (array);
    return temp;
}

electron* add_element(electron* array, int sizeOfArray, electron e) {
    electron* temp = malloc((sizeOfArray + 1) * sizeof(electron));
    for (int i = 0; i < sizeOfArray; i++) {
        temp[i] = array[i];
    }
    temp[sizeOfArray] = e;
    free(array);
    return temp;
}

void update(electron* e, float electronSize) {
    e->position = Vector2Add(e->position, e->velocity);
    e->velocity = Vector2Add(e->velocity, e->acceleration);
    e->acceleration = Vector2Scale(e->acceleration, 0.99);

    if ((e->position.x >= (GetScreenWidth() - electronSize)) || (e->position.x <= electronSize)) {
e->velocity.x *= -1.0f;
e->acceleration.x *= -1.0f;
    }
        if ((e->position.y >= (GetScreenHeight() - electronSize)) || (e->position.y <= electronSize)){ 
            e->velocity.y *= -1.0f;
            e->acceleration.y *= -1.0f;
        }
        e->velocity = Vector2ClampValue(e->velocity, 0, 3);
        e->acceleration = Vector2ClampValue(e->acceleration, 0, 3);

}
