#include "game.h"
#include "raymath.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>


void createExplosion(Vector3* explosions, float x, float y) {
    int p = 0;
    while (explosions[p].z != 0 && p < 9) {
        ++p;
    }
    explosions[p].z = 1;
    explosions[p].x = x;
    explosions[p].y = y;
}

void updateExplosions(Vector3* explosions, float electronSize) {
    for(int i = 0; i < 10; ++i) {
        if(explosions[i].z > 0) {
            explosions[i].z = explosions[i].z + 1;
        }
        if(explosions[i].z > electronSize * 5) {
            explosions[i].z = 0;
        }
    }
}

void startGame(enum GameState* state, electron* electrons, float* score, int* numElectrons, float* electronTimer, Color* bckgColor, int* positronCounter) {
      *state = GAME;
      SetMousePosition(GetScreenWidth() / 2, GetScreenHeight() / 2);
      HideCursor();
      *score = 0;
      *positronCounter = 0;
      memset(electrons, 0, sizeof electrons);
      *numElectrons = 3;
      *electronTimer = 0;
      *state = GAME;
      *bckgColor = SKYBLUE;
      for(int i = 0; i < *numElectrons; ++i) {
        int r1 = rand() % (GetScreenWidth() + 1);
        int r2 = rand() % (GetScreenHeight() + 1);
        electron e = makeElectron(r1, r2, -1);
        electrons[i] = e; 
      }
}

void updateGame(electron* electrons, int* numElectrons, Vector2 mousePos, Vector3* explosions, float electronSize, float k) {
    for(int i = 0; i < *numElectrons; i++) {
        for(int j = 0; j < *numElectrons; j++) {
            if (i == j) {
                continue;
            }
            Vector2 diff = { electrons[i].position.x - electrons[j].position.x, electrons[i].position.y - electrons[j].position.y };
            float mag = Vector2Length(diff);
            Vector2 dir = Vector2Normalize(diff);
            
            // attraction direction
            dir = Vector2Scale(dir, electrons[i].charge);
            dir = Vector2Scale(dir, electrons[j].charge);

            Vector2 strength = {  k / (mag * mag), k / (mag * mag)};
            Vector2 final = Vector2Multiply(dir, strength);
            electrons[i].acceleration = Vector2Add(electrons[i].acceleration, final);

            //check for positron/electron collision
            if(CheckCollisionCircles(electrons[i].position, electronSize, electrons[j].position, electronSize) && electrons[i].charge != electrons[j].charge) {
                electrons[i].active = false;
                electrons[j].active = false;
                --(*numElectrons);
                --(*numElectrons);

                createExplosion(explosions, electrons[i].position.x, electrons[i].position.y);
            }
        }
        updateElectron(&electrons[i], electronSize);

        /*
        if(force > 0) {
            Vector2 forceDiff = { electrons[i].position.x - mousePos.x, electrons[i].position.y - mousePos.y };
            float forceMag = Vector2Length(forceDiff);
            Vector2 forceDir = Vector2Normalize(forceDiff);
            Vector2 forceStrength = { k / (forceMag * forceMag), k /(forceMag * forceMag) };
            Vector2 forceFinal = Vector2Multiply(forceDir, forceStrength);
            forceFinal = Vector2Scale(forceFinal, force);
            electrons[i].acceleration = Vector2Add(electrons[i].acceleration,  forceFinal);
        }*/
        // manage electrons deleting
    }
        electron temp[256];
        int i = 0;
        int j = 0;
        while(i < *numElectrons) {
            if(electrons[j].active) {
                temp[i] = electrons[j];
                ++i;
            }
            ++j;
        }
        memcpy(electrons, temp, sizeof(electrons));
}

void drawGame(electron* electrons, int numElectrons, float electronSize, Color electronColor, Color positronColor, float positronCounter, float positronSpawnRate, float spawnSpeed, float electronTimer, Vector3* explosions, float nextX, float nextY) {
    for(int i = 0; i < numElectrons; i++) {
        if(electrons[i].charge == -1) {
            DrawCircleV(electrons[i].position, electronSize, electronColor);
        } else {
            DrawCircleV(electrons[i].position, electronSize, positronColor);
        }
    }
    if(electronTimer > spawnSpeed - 1) {
        Vector2 pos = { nextX, nextY };
        if(positronCounter>positronSpawnRate-1) {
            DrawCircleV(pos, electronSize * (1 - (electronTimer - spawnSpeed)), ColorAlpha(positronColor, 0.5f));
        } else {
            DrawCircleV(pos, electronSize * (1- (electronTimer - spawnSpeed)), ColorAlpha(electronColor, 0.5f));
        }
    }
    for(int i = 0; i < 10; ++i) {
        if(explosions[i].z > 1) {
            Vector2 pos = { explosions[i].x, explosions[i].y };
            BeginBlendMode(BLEND_ALPHA);
            DrawCircleV(pos, 50 - explosions[i].z, CLITERAL(Color){ 255, 50, 0, 128 });
            DrawCircleV(pos, explosions[i].z, CLITERAL(Color){ 255, 0, 0, 128 });
            DrawCircleV(pos, 5 * electronSize, CLITERAL(Color){ 255, 105, 0, 128 });
            EndBlendMode();
        }
    }
}
