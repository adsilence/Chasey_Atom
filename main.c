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
    PAUSE,
    UI,
    END
};

void drawUI(enum GameState state, float score, bool mouseOverResume, bool mouseOverReturn, bool mouseOverStart, bool mouseOverQuit, bool mouseOverRestart, bool mouseOverMenu) {
    if(state == GAME || state == UI) {
        DrawText(TextFormat("Score: %d", (int)score), 10, 10, 20, BLACK);
    }

    if (state == END) {
        const char* scoreText = TextFormat("Score: %d", (int)score);
        DrawText(scoreText, (GetScreenWidth() / 2) - (MeasureText(scoreText, 30) / 2), GetScreenHeight() / 2, 30, BLACK);

        if(mouseOverRestart) {
            DrawText(TextFormat("New Game"), (GetScreenWidth() / 2) - (MeasureText("New Game", 30) / 2), (GetScreenHeight() / 2) + 100, 30, BLACK);
        } else {
            DrawText(TextFormat("New Game"), (GetScreenWidth() / 2) - (MeasureText("New Game", 30) / 2), (GetScreenHeight() / 2) + 100, 30, WHITE);
        }
        if(mouseOverMenu) {
            DrawText(TextFormat("Return to Menu"), (GetScreenWidth() / 2) - (MeasureText("Return to Menu", 30) / 2), (GetScreenHeight() / 2) + 200, 30, BLACK);
        } else {
            DrawText(TextFormat("Return to Menu"), (GetScreenWidth() / 2) - (MeasureText("Return to Menu", 30) / 2), (GetScreenHeight() / 2) + 200, 30, WHITE);
        }
    }

    if(state == UI) {
        BeginBlendMode(BLEND_ALPHA);
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), CLITERAL(Color){ 0, 0, 0, 128 });
        EndBlendMode();
        if(mouseOverResume) {
            DrawText(TextFormat("Resume"), (GetScreenWidth() / 2) - (MeasureText("Resume", 30) / 2), GetScreenHeight() / 3, 30, RED);
        } else {
            DrawText(TextFormat("Resume"), (GetScreenWidth() / 2) - (MeasureText("Resume", 30) / 2), GetScreenHeight() / 3, 30, WHITE);
        }
        if(mouseOverReturn) {
            DrawText(TextFormat("Return to Menu"), (GetScreenWidth() / 2) - (MeasureText("Return to Menu", 30) / 2), (GetScreenHeight() / 3) + 100, 30, RED);
        } else {
            DrawText(TextFormat("Return to Menu"), (GetScreenWidth() / 2) - (MeasureText("Return to Menu", 30) / 2), (GetScreenHeight() / 3) + 100, 30, WHITE);
        }
    }

    if(state == START) {
        DrawText(TextFormat("Chasey Atom"), 20, 20, 50, WHITE);
        if(mouseOverStart) {
            DrawText(TextFormat("Start Game"), 20, GetScreenHeight() - 200, 30, RED);
        } else {
            DrawText(TextFormat("Start Game"), 20, GetScreenHeight() - 200, 30, WHITE);
        }
        if(mouseOverQuit) {
            DrawText(TextFormat("Quit to Desktop"), 20, GetScreenHeight() - 100, 30, RED);
        } else {
            DrawText(TextFormat("Quit to Desktop"), 20, GetScreenHeight() - 100, 30, WHITE);
        }
    }
}

void startGame(enum GameState* state, electron* electrons, float* score, int* size, float* time, Color* bckgColor, int* positronCounter) {
      *state = GAME;
      SetMousePosition(GetScreenWidth() / 2, GetScreenHeight() / 2);
      HideCursor();
      *score = 0;
      *positronCounter = 0;
      memset(electrons, 0, sizeof electrons);
      *size = 3;
      *time = 0;
      *state = GAME;
      *bckgColor = SKYBLUE;
      for(int i = 0; i < *size; ++i) {
        int r1 = rand() % (GetScreenWidth() + 1);
        int r2 = rand() % (GetScreenHeight() + 1);
        electron e = makeElectron(r1, r2, -1);
        electrons[i] = e; 
      }
}

void manageUIInteractions(enum GameState* state, electron* electrons, float* score, int* size, float* time, Color* bckgColor, bool* paused, Vector2 mousePos, int* positronCounter, bool* mouseOverResume, Rectangle resumeBox, bool* mouseOverReturn, Rectangle returnBox, bool* mouseOverStart, Rectangle startBox, bool* mouseOverQuit, Rectangle quitBox, bool* mouseOverRestart, Rectangle restartBox, bool* mouseOverMenu, Rectangle menuBox, bool* shouldClose) {
      //check for ui interactions
      if (*state == UI) {
        if (CheckCollisionPointRec(GetMousePosition(), returnBox)) *mouseOverReturn = true;
        else *mouseOverReturn = false;

        if(*mouseOverReturn && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            *state = START;
            *paused = false;
        } 

        if (CheckCollisionPointRec(GetMousePosition(), resumeBox)) *mouseOverResume = true;
        else *mouseOverResume = false;

        if(*mouseOverResume && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
              *paused = !(*paused);
              *state = GAME;
              SetMousePosition(mousePos.x, mousePos.y);
              HideCursor();
        }
      }

      if (*state == START) {
          if(CheckCollisionPointRec(GetMousePosition(), startBox)) *mouseOverStart = true;
          else *mouseOverStart = false;

          if(*mouseOverStart && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
              startGame(state, electrons, score, size, time, bckgColor, positronCounter);
          }

          if(CheckCollisionPointRec(GetMousePosition(), quitBox)) *mouseOverQuit = true;
          else *mouseOverQuit = false;

          if(*mouseOverQuit && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
              *shouldClose = true;
          }
      }
      if(*state == END) {
          if(CheckCollisionPointRec(GetMousePosition(), restartBox)) *mouseOverRestart = true;
          else *mouseOverRestart = false;

          if(*mouseOverRestart && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
              startGame(state, electrons, score, size, time, bckgColor, positronCounter);
          }

          if(CheckCollisionPointRec(GetMousePosition(), menuBox)) *mouseOverMenu = true;
          else *mouseOverMenu = false;

          if(*mouseOverMenu && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
              *state = START;
              *bckgColor = SKYBLUE;
          }
      }
}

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
  //HideCursor();

  // create electrons
  int size = 10;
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
  int positronSpawnRate = 4; //one in every 5 spawn is positron
  float spawnSpeed = 5; //new spawn every 4 sec

  Color eSpawnColor = ColorAlpha(YELLOW, 0.5f);
  Color pSpawnColor = ColorAlpha(DARKBLUE, 0.5f);

  // powerup stuff
  bool forceReady = true;
  float force = 0;

  // engine vars
  float time = GetFrameTime();
  Color bckgColor = SKYBLUE;
  enum GameState state = START;

  bool paused = false;
  float score = 0;
  int nextX = rand() % (screenWidth + 1);
  int nextY = rand() % (screenHeight + 1);

  Vector3 explosions[10];
  for(int i = 0; i < 10; ++i) {
      explosions[i] = Vector3Zero(); 
  }

  //UI
  bool mouseOverResume = false;
  Rectangle resumeBox = { (GetScreenWidth() / 2) - (MeasureText("Resume", 30) / 2), GetScreenHeight() / 3, MeasureText("Resume", 30), 30 };
  bool mouseOverReturn = false;
  Rectangle returnBox = { (GetScreenWidth() / 2) - (MeasureText("Return to Menu", 30) / 2), (GetScreenHeight() / 3) + 100, MeasureText("Return to Menu", 30), 30 };

  bool mouseOverStart = false;
  Rectangle startBox = { 20, GetScreenHeight() - 200, MeasureText("Start Game", 30), 30 };
  bool mouseOverQuit = false;
  Rectangle quitBox = { 20, GetScreenHeight() - 100, MeasureText("Quit to Desktop", 30), 30 };

  bool mouseOverRestart = false;
  Rectangle restartBox = { (GetScreenWidth() / 2) - (MeasureText("New Game", 30) / 2), (GetScreenHeight() / 2) + 100, MeasureText("New Game", 30), 30 };
  bool mouseOverMenu = false;
  Rectangle menuBox = { (GetScreenWidth() / 2) - (MeasureText("Return to Menu", 30) / 2), (GetScreenHeight() / 2) + 200, MeasureText("Return to Menu", 30), 30 };

  // main loop
  while (!shouldClose && !WindowShouldClose()) {
      //input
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

      //reset game
      if(IsKeyPressed(KEY_R)) {
            startGame(&state, electrons, &score, &size, &time, &bckgColor, &positronCounter);
      }

      if(!paused) {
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

                    int p = 0;
                    while (explosions[p].z != 0 && p < 9) {
                        ++p;
                    }
                    explosions[p].z = 1;
                    explosions[p].x = electrons[i].position.x;
                    explosions[p].y = electrons[i].position.y;
                }
            }
            update(&electrons[i], electronSize);

            if(force > 0) {
                Vector2 forceDiff = { electrons[i].position.x - mousePos.x, electrons[i].position.y - mousePos.y };
                float forceMag = Vector2Length(forceDiff);
                Vector2 forceDir = Vector2Normalize(forceDiff);
                Vector2 forceStrength = { k / (forceMag * forceMag), k /(forceMag * forceMag) };
                Vector2 forceFinal = Vector2Multiply(forceDir, forceStrength);
                forceFinal = Vector2Scale(forceFinal, force);
                electrons[i].acceleration = Vector2Add(electrons[i].acceleration,  forceFinal);
            }
        }
        force = 0;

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
        if(state == GAME) {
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
        }

        if(state == GAME) {
            //update player
            mousePos = GetMousePosition();

            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                force = 100; 
            }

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

        for(int i = 0; i < 10; ++i) {
            if(explosions[i].z > 0) {
                explosions[i].z = explosions[i].z + 1;
            }
            if(explosions[i].z > electronSize * 5) {
                explosions[i].z = 0;
            }
        }
      }
      manageUIInteractions(&state, electrons, &score, &size, &time, &bckgColor, &paused, mousePos, &positronCounter, &mouseOverResume, resumeBox, &mouseOverReturn, returnBox, &mouseOverStart, startBox, &mouseOverQuit, quitBox, &mouseOverRestart, restartBox, &mouseOverMenu, menuBox, &shouldClose);
      

    //render
    BeginDrawing();
	    ClearBackground(bckgColor);
        if(state == GAME || state == UI) {
	        DrawCircleV(mousePos, electronSize, RAYWHITE);
            if(forceReady) {
                DrawCircleLinesV(mousePos, electronSize, BLUE);
            }
        }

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
        drawUI(state, score, mouseOverResume, mouseOverReturn, mouseOverStart, mouseOverQuit, mouseOverRestart, mouseOverMenu);
    EndDrawing();

  }

  //close 
  CloseWindow();
  return 0;
}
