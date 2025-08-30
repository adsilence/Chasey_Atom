#include "raylib.h"

#include "electron.h"
#ifndef GAME_H
#define GAME_H

enum GameState {
    START,
    GAME,
    PAUSE,
    UI,
    END
};

void createExplosion(Vector3* explosions, float x, float y);
void updateExplosions(Vector3* explosions, float electronSize);
void startGame(enum GameState* state, electron* electrons, float* score, int* size, float* electronTimer, Color* bckgColor, int* positronCounter);
void updateGame(electron* electrons, int* numElectrons, Vector2 mousePos, Vector3* explosions, float electronsSize, float k);
void drawGame(electron* electrons, int numElectrons, float electronSize, Color electronColor, Color positronColor, float positronCounter, float positronSpawnRate, float spawnSpeed, float electronTimer, Vector3* explosions, float nextX, float nextY);

#endif
