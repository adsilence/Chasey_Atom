#include "raylib.h"
#include "raymath.h"

#include "electron.h"

#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>


int main() {
  // raylib setup
  const int screenWidth = 800;
  const int screenHeight = 600;
  InitWindow(screenWidth, screenHeight, "raylib basic window");
  SetTargetFPS(144);

  // setup player
  Vector2 mousePos = { -100.0f, -100.0f };
  HideCursor();

  // create electrons
  electron* electrons;
  int size = 10;
  electrons = (electron*)malloc(size * sizeof(electron));

  
  //electrons
  srand(time(NULL));
  for(int i = 0; i < size; ++i){
    int r1 = rand() % (screenWidth + 1);
    int r2 = rand() % (screenHeight + 1);
    electron e = makeElectron(r1, r2, -1);
    electrons[i] = e; 
  }

  
  float k = 10.1;
  float electronSize = 10;
  int positronCounter = 0;
  float time = GetFrameTime();

  // main loop
  while (!WindowShouldClose()) {

    //update
    mousePos = GetMousePosition();

    //electron physics logic
    for(int i = 0; i < size; i++) {
        for(int j = 0; j < size; j++) {
            if (i == j) {
                continue;
            }
            Vector2 diff = { electrons[i].position.x - electrons[j].position.x, electrons[i].position.y - electrons[j].position.y };
            float mag = Vector2Length(diff);
            Vector2 dir = Vector2Normalize(diff);
            dir = Vector2Scale(dir, electrons[i].charge);
            dir = Vector2Scale(dir, electrons[j].charge);
            Vector2 strength = {  k / (mag * mag), k / (mag * mag)};
            Vector2 final = Vector2Multiply(dir, strength);
            electrons[i].acceleration = Vector2Add(electrons[i].acceleration, final);

            if(CheckCollisionCircles(electrons[i].position, electronSize, electrons[j].position, electronSize) && electrons[i].charge != electrons[j].charge) {
                electrons = remove_element(electrons, size, j);
                electrons = remove_element(electrons, size, i);
                --size;              
                --size;              
            }
        }
    }

    //update electrons 
    for(int i = 0; i < size; i++) {
        update(&electrons[i], electronSize);
        if(CheckCollisionCircles(electrons[i].position, electronSize, mousePos, electronSize)) {
        }
    }

    time += GetFrameTime();
    if(time > 3) {
        time = 0;
        ++positronCounter;
        electron e;
        int r1 = rand() % (screenWidth + 1);
        int r2 = rand() % (screenHeight + 1);
        if(positronCounter>3) {
            e = makeElectron(r1, r2, 1);
            positronCounter = 0;
        } else {
            e = makeElectron(r1, r2, -1);
        }
        electrons = add_element(electrons, size, e);
        ++size;
    }

    //render
    BeginDrawing();
	    ClearBackground(SKYBLUE);
	    DrawCircleV(mousePos, electronSize, RAYWHITE);

        for(int i = 0; i < size; i++) {
            if(electrons[i].charge == -1) {
                DrawCircleV(electrons[i].position, electronSize, YELLOW);
            } else {
                DrawCircleV(electrons[i].position, electronSize, DARKBLUE);
            }
        }

    EndDrawing();

  }

  //close 
  CloseWindow();
  free(electrons);
  return 0;
}
