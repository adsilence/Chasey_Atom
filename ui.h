#include "raylib.h"

enum GameState {
    START,
    GAME,
    PAUSE,
    UI,
    END
};

typedef struct {
    bool over;
    Rectangle hitBox;
    const char* text;
    int size;
    float x;
    float y;
} Button;

Button makeButtonCenter(const char* text, int size, float x, float y) {
    Button b;
    b.over = false;
    Rectangle hitBox = { x - (MeasureText(text, size) / 2), y, MeasureText(text, size), size };
    b.hitBox = hitBox;
    b.size = size;
    b.x = x - (MeasureText(text, size) / 2);
    b.y = y;
    b.text = text;
    return b;
}

Button makeButtonLeft(const char* text, int size, float x, float y) {
    Button b;
    Rectangle hitBox = { x, y, MeasureText(text, size), size };
    b.hitBox = hitBox;
    b.size = size;
    b.x = x;
    b.y = y;
    b.text = text;
    return b;
}

void drawButton(Button b, Color inactiveColor, Color activeColor) {
    if(b.over) {
       DrawText(TextFormat(b.text), b.x, b.y, b.size, activeColor);
    } else {
       DrawText(TextFormat(b.text), b.x, b.y, b.size, inactiveColor);
    }
}


void drawUI(enum GameState state, float score, Button resumeButton, Button returnButton, Button startButton, Button quitButton, Button restartButton, Button menuButton) {
    if(state == GAME || state == UI) {
        DrawText(TextFormat("Score: %d", (int)score), 10, 10, 20, BLACK);
    }

    if (state == END) {
        const char* scoreText = TextFormat("Score: %d", (int)score);
        DrawText(scoreText, (GetScreenWidth() / 2) - (MeasureText(scoreText, 30) / 2), GetScreenHeight() / 2, 30, BLACK);

        drawButton(restartButton, WHITE, BLACK);
        drawButton(menuButton, WHITE, BLACK);
    }

    if(state == UI) {
        BeginBlendMode(BLEND_ALPHA);
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), CLITERAL(Color){ 0, 0, 0, 128 });
        EndBlendMode();

        drawButton(resumeButton, WHITE, RED);
        drawButton(returnButton, WHITE, RED);
    }

    if(state == START) {
        DrawText(TextFormat("Chasey Atom"), 20, 20, 50, WHITE);
        drawButton(startButton, WHITE, RED);
        drawButton(quitButton, WHITE, RED);
    }
}

void manageUIInteractions(enum GameState* state, electron* electrons, float* score, int* size, float* electronTimer, Color* bckgColor, bool* paused, Vector2 mousePos, int* positronCounter, bool* shouldClose, bool* restartFlag, Button* resumeButton, Button* returnButton, Button* startButton, Button* quitButton, Button* restartButton, Button* menuButton) {
      //check for ui interactions
      if (*state == UI) {
        if (CheckCollisionPointRec(GetMousePosition(), returnButton->hitBox)) returnButton->over = true;
        else returnButton->over = false;

        if(returnButton->over && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            *state = START;
            *paused = false;
        } 

        if (CheckCollisionPointRec(GetMousePosition(), resumeButton->hitBox)) resumeButton->over = true;
        else resumeButton->over = false;

        if(resumeButton->over && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
              *paused = !(*paused);
              *state = GAME;
              SetMousePosition(mousePos.x, mousePos.y);
              HideCursor();
        }
      }

      if (*state == START) {
          if(CheckCollisionPointRec(GetMousePosition(), startButton->hitBox)) startButton->over = true;
          else startButton->over = false;

          if(startButton->over && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
              *restartFlag = true;
          }

          if(CheckCollisionPointRec(GetMousePosition(), quitButton->hitBox)) quitButton->over = true;
          else quitButton->over = false;

          if(quitButton->over && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
              *shouldClose = true;
          }
      }
      if(*state == END) {
          if(CheckCollisionPointRec(GetMousePosition(), restartButton->hitBox)) restartButton->over = true;
          else restartButton->over = false;

          if(restartButton->over && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
              *restartFlag = true;
          }

          if(CheckCollisionPointRec(GetMousePosition(), menuButton->hitBox)) menuButton->over = true;
          else menuButton->over = false;

          if(menuButton->over && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
              *state = START;
              *bckgColor = SKYBLUE;
          }
      }
}
