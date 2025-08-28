#include "raylib.h"
#include "raymath.h"

#include "electron.h"

#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

enum GameState {
    START,
    GAME,
    END
};

int main() {
  // raylib setup
  const int screenWidth = 800;
  const int screenHeight = 600;
  InitWindow(screenWidth, screenHeight, "Chasey Atom");
  SetTargetFPS(144);

  // setup player
  Vector2 mousePos = { -100.0f, -100.0f };
  HideCursor();

  // create electrons
  int size = 3;
  int maxSize = 256;
  electron electrons[maxSize];
  
  //electrons
  srand(time(NULL)); // call once for seed
  for(int i = 0; i < size; ++i){
    int r1 = rand() % (screenWidth + 1);
    int r2 = rand() % (screenHeight + 1);
    electron e = makeElectron(r1, r2, -1);
    electrons[i] = e; 
  }

  
  // game vars
  float k = 10.1;
  float electronSize = 10;
  int positronCounter = 0;
  int positronSpawnRate = 3; //one in every 5 spawn is positron
  float spawnSpeed = 4; //new spawn every 4 sec
  float score = 0;
  int nextX = rand() % (screenWidth + 1);
  int nextY = rand() % (screenHeight + 1);

  Color eSpawnColor = ColorAlpha(YELLOW, 0.5f);
  Color pSpawnColor = ColorAlpha(DARKBLUE, 0.5f);

  // engine vars
  float time = GetFrameTime();
  Color bckgColor = SKYBLUE;
  enum GameState state = GAME;

  // main loop
  while (!WindowShouldClose()) {
    //electron physics logic
    for(int i = 0; i < size; i++) {
        for(int j = 0; j < size; j++) {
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
                --size;
                --size;
            }
        }
        update(&electrons[i], electronSize);
    }

    // manage electrons deleting
    electron temp[256];
    int i = 0;
    int j = 0;
    while(i < size) {
        if(electrons[j].active) {
            temp[i] = electrons[j];
            ++i;
        }
        ++j;
    }
    memcpy(electrons, temp, sizeof(electrons));

    // add electron every 3 sec
    time += GetFrameTime();
    if(time > spawnSpeed && size != maxSize) {
        time = 0;
        ++positronCounter;
        electron e;
        if(positronCounter>positronSpawnRate) {
            e = makeElectron(nextX, nextY, 1);
            positronCounter = 0;
        } else {
            e = makeElectron(nextX, nextY, -1);
        }
        nextX = rand() % (screenWidth + 1);
        nextY = rand() % (screenHeight + 1);
        electrons[size] = e;
        ++size;
    }

    if(state == GAME) {
        //update player
        mousePos = GetMousePosition();

        //update electrons 
        for(int i = 0; i < size; i++) {
            if(CheckCollisionCircles(electrons[i].position, electronSize, mousePos, electronSize)) {
                if(electrons[i].charge == -1) {
                    bckgColor = RED;
                    state = END;
                    ShowCursor();
                }
                if(electrons[i].charge == 1) {
                    score += 10;
                    electrons[i].active = false;
                    --size;
                }
            }
        }
        score += GetFrameTime();
    }


    //render
    BeginDrawing();
	    ClearBackground(bckgColor);
	    DrawCircleV(mousePos, electronSize, RAYWHITE);

        for(int i = 0; i < size; i++) {
            if(electrons[i].charge == -1) {
                DrawCircleV(electrons[i].position, electronSize, YELLOW);
            } else {
                DrawCircleV(electrons[i].position, electronSize, DARKBLUE);
            }
        }
        if(time > spawnSpeed - 1) {
            Vector2 pos = { nextX, nextY };
            if(positronCounter>positronSpawnRate-1) {
                DrawCircleV(pos, electronSize * (1 - (time - spawnSpeed)), pSpawnColor);
            } else {
                DrawCircleV(pos, electronSize * (1- (time - spawnSpeed)), eSpawnColor);
            }
        }
        DrawText(TextFormat("Score: %d", (int)score), 10, 10, 20, BLACK);
    EndDrawing();

  }

  //close 
  CloseWindow();
  return 0;
}
