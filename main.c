#include "raylib.h"
#include "raymath.h"

#include "electron.h"
#include "ui.h"
#include "game.h"

#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>



int main() {
  // raylib setup
  const int screenWidth = 800;
  const int screenHeight = 600;
  InitWindow(screenWidth, screenHeight, "Chasey Atom");
  SetTargetFPS(144);
  SetExitKey(KEY_NULL);
  bool shouldClose= false;

  // setup player
  Vector2 mousePos = { -100.0f, -100.0f };

  // create electrons
  int numElectrons = 10;
  int maxSize = 256;
  electron electrons[maxSize];
  
  // electrons initial for background
  srand(time(NULL)); // call once for seed
  for(int i = 0; i < numElectrons; ++i){
    int r1 = rand() % (screenWidth + 1);
    int r2 = rand() % (screenHeight + 1);
    electron e = makeElectron(r1, r2, -1);
    electrons[i] = e; 
  }

  // create explosions effect array
  Vector3 explosions[10];
  for(int i = 0; i < 10; ++i) {
      explosions[i] = Vector3Zero(); 
  }
  
  // game vars
  float k = 10.1;
  float electronSize = 10;
  int positronCounter = 0;
  int positronSpawnRate = 4; //one in every 5 spawn is positron
  float spawnSpeed = 5; //new spawn every 4 sec
  float score = 0;
  int nextX = rand() % (screenWidth + 1);
  int nextY = rand() % (screenHeight + 1);


  // engine vars
  float electronTimer = GetFrameTime();
  Color bckgColor = SKYBLUE;
  enum GameState state = START;
  bool restartFlag = false;
  bool paused = false;



  // start menu
  Button resumeButton = makeButtonCenter("Resume", 30, screenWidth / 2, screenHeight / 3);
  Button returnButton = makeButtonCenter("Return to Menu", 30, screenWidth / 2, (screenHeight / 3) + 100);
  // pause menu
  Button startButton = makeButtonLeft("Start Game", 30, 20, screenHeight - 200);
  Button quitButton = makeButtonLeft("Quit to Desktop", 30, 20, screenHeight - 100);
  // end menu
  Button restartButton = makeButtonCenter("New Game", 30, screenWidth / 2, (screenHeight / 2) + 100);
  Button menuButton = makeButtonCenter("Return to Menu", 30, screenWidth / 2, (screenHeight / 2) + 200);

  // main loop
  while (!shouldClose && !WindowShouldClose()) {
      // manage input
      if(IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ESCAPE)) {
          if(state == UI) {
              paused = !paused;
              state = GAME;
              SetMousePosition(mousePos.x, mousePos.y);
              HideCursor();
          } else if (state == GAME) {
              paused = !paused;
              state = UI;
              ShowCursor();
          }
      }
      if(IsKeyPressed(KEY_R)) {
          restartFlag = true;
      }

      // game logic
      if(!paused) {
          // electron physics logic
          updateGame(electrons, &numElectrons, mousePos, explosions, electronSize, k);
        }


        // add electron every 3 sec
        if(state == GAME) {
            electronTimer += GetFrameTime();
            if(electronTimer > spawnSpeed && numElectrons != maxSize) {
                electronTimer = 0;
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
                electrons[numElectrons] = e;
                ++numElectrons;
            }
        }

        if(state == GAME) {
            //update player
            mousePos = GetMousePosition();

            // check for player / electron colisions 
            for(int i = 0; i < numElectrons; i++) {
                if(CheckCollisionCircles(electrons[i].position, electronSize, mousePos, electronSize)) {
                    if(electrons[i].charge == -1) {
                        bckgColor = RED;
                        state = END;
                        ShowCursor();
                        createExplosion(explosions, mousePos.x, mousePos.y);
                    }
                    if(electrons[i].charge == 1) {
                        score += 10;
                        electrons[i].active = false;
                        --numElectrons;
                    }
                }
            }
            score += GetFrameTime();
        }

        updateExplosions(explosions, electronSize);
      manageUIInteractions(&state, electrons, &score, &numElectrons, &electronTimer, &bckgColor, &paused, mousePos, &positronCounter, &shouldClose, &restartFlag, &resumeButton, &returnButton, &startButton, &quitButton, &restartButton, &menuButton);
      

    //render
    BeginDrawing();
	    ClearBackground(bckgColor);
        // draw player
        if(state == GAME || state == UI) {
	        DrawCircleV(mousePos, electronSize, RAYWHITE);
        }

        // draw electrons & explosions
        drawGame(electrons, numElectrons, electronSize, YELLOW, DARKBLUE, positronCounter, positronSpawnRate, spawnSpeed, electronTimer, explosions, nextX, nextY);

        // draw UI
        drawUI(state, score, resumeButton, returnButton, startButton, quitButton, restartButton, menuButton);
    EndDrawing();

    if(restartFlag) {
        restartFlag = false;
        startGame(&state, electrons, &score, &numElectrons, &electronTimer, &bckgColor, &positronCounter);    
    }
}

  //close 
  CloseWindow();
  return 0;
}
