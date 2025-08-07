#include "raylib.h"
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define NUM_PIPES 3
#define PIPE_WIDTH 80
#define PIPE_SPACING 300

// Difficulty settings
int GRAVITY = 1500;
int JUMP_SPEED = -300;
int PIPE_SPEED = 200;
int GAP_HEIGHT = 200;

typedef enum {
    MENU,
    DIFFICULTY,
    PLAYING,
    GAME_OVER
} GameState;

typedef enum {
    EASY,
    MEDIUM,
    HARD
} Difficulty;

Difficulty currentDifficulty = MEDIUM;

void SetDifficulty(Difficulty diff) {
    switch (diff) {
        case EASY:
            GRAVITY = 1000;
            PIPE_SPEED = 150;
            GAP_HEIGHT = 250;
            break;
        case MEDIUM:
            GRAVITY = 1500;
            PIPE_SPEED = 200;
            GAP_HEIGHT = 200;
            break;
        case HARD:
            GRAVITY = 2000;
            PIPE_SPEED = 300;
            GAP_HEIGHT = 150;
            break;
    }
}

typedef struct Pipe {
    float x;
    float gapY;
    bool passed;
} Pipe;

int main(void) {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Flappy Bird - Raylib");
    InitAudioDevice();
    SetTargetFPS(60);

    
    Texture2D menuBackground = LoadTexture("menu_background.jpg");

    Sound jumpSound = LoadSound("jump.wav");
    Sound pointSound = LoadSound("coin.wav");
    Sound gameOverSound = LoadSound("lose.wav");

    GameState state = MENU;
    float birdY = SCREEN_HEIGHT / 2;
    float birdSpeed = 0;
    int score = 0;
    bool playedGameOverSound = false;

    Pipe pipes[NUM_PIPES];

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        if (state == MENU) {
            if (IsKeyPressed(KEY_ENTER)) {
                SetDifficulty(currentDifficulty);
                birdY = SCREEN_HEIGHT / 2;
                birdSpeed = 0;
                score = 0;
                playedGameOverSound = false;
                for (int i = 0; i < NUM_PIPES; i++) {
                    pipes[i].x = SCREEN_WIDTH + i * PIPE_SPACING;
                    pipes[i].gapY = rand() % (SCREEN_HEIGHT - GAP_HEIGHT - 100) + 50;
                    pipes[i].passed = false;
                }
                state = PLAYING;
            } else if (IsKeyPressed(KEY_D)) {
                state = DIFFICULTY;
            }
        } else if (state == DIFFICULTY) {
            if (IsKeyPressed(KEY_ONE)) {
                currentDifficulty = EASY;
                state = MENU;
            } else if (IsKeyPressed(KEY_TWO)) {
                currentDifficulty = MEDIUM;
                state = MENU;
            } else if (IsKeyPressed(KEY_THREE)) {
                currentDifficulty = HARD;
                state = MENU;
            } else if (IsKeyPressed(KEY_B)) {
                state = MENU;
            }
        } else if (state == PLAYING) {
            if (IsKeyPressed(KEY_SPACE)) {
                birdSpeed = JUMP_SPEED;
                PlaySound(jumpSound);
            }

            birdSpeed += GRAVITY * dt;
            birdY += birdSpeed * dt;

            for (int i = 0; i < NUM_PIPES; i++) {
                pipes[i].x -= PIPE_SPEED * dt;

                if (!pipes[i].passed && pipes[i].x + PIPE_WIDTH < SCREEN_WIDTH / 2 - 20) {
                    score++;
                    pipes[i].passed = true;
                    PlaySound(pointSound);
                }

                if (pipes[i].x + PIPE_WIDTH < 0) {
                    pipes[i].x = SCREEN_WIDTH;
                    pipes[i].gapY = rand() % (SCREEN_HEIGHT - GAP_HEIGHT - 100) + 50;
                    pipes[i].passed = false;
                }

                if ((SCREEN_WIDTH / 2 - 20 < pipes[i].x + PIPE_WIDTH && SCREEN_WIDTH / 2 + 20 > pipes[i].x) &&
                    (birdY < pipes[i].gapY || birdY + 20 > pipes[i].gapY + GAP_HEIGHT)) {
                    state = GAME_OVER;
                }
            }

            if (birdY < 0 || birdY + 20 > SCREEN_HEIGHT) {
                state = GAME_OVER;
            }
        } else if (state == GAME_OVER && !playedGameOverSound) {
            PlaySound(gameOverSound);
            playedGameOverSound = true;
        }

        BeginDrawing();

        
        if (state == MENU) {
            DrawTexturePro(
    menuBackground,
    (Rectangle){0, 0, (float)menuBackground.width, (float)menuBackground.height},
    (Rectangle){0, 0, SCREEN_WIDTH, SCREEN_HEIGHT},
    (Vector2){0, 0},
    0.0f,
    WHITE
);

        } else {
            ClearBackground(BLACK); // 
        }

        if (state == MENU) {
            DrawText("FLAPPY BIRD", SCREEN_WIDTH / 2 - 150, SCREEN_HEIGHT / 2 - 80, 50, BLACK);
            DrawText("Press ENTER to Start", SCREEN_WIDTH / 2 - 170, SCREEN_HEIGHT / 2, 30, RED);
            DrawText("Press D to Change Difficulty", SCREEN_WIDTH / 2 - 170, SCREEN_HEIGHT / 2 + 40, 25, BLACK);

            const char* diffText = (currentDifficulty == EASY) ? "Easy" :
                                   (currentDifficulty == MEDIUM) ? "Medium" : "Hard";
            DrawText(TextFormat("Current Difficulty: %s", diffText), 10, 60, 25, ORANGE);

        } else if (state == DIFFICULTY) {
            DrawText("Select Difficulty", SCREEN_WIDTH / 2 - 150, SCREEN_HEIGHT / 2 - 100, 40, LIGHTGRAY);
            DrawText("1 - Easy", SCREEN_WIDTH / 2 - 50, SCREEN_HEIGHT / 2 - 30, 30, GREEN);
            DrawText("2 - Medium", SCREEN_WIDTH / 2 - 50, SCREEN_HEIGHT / 2 + 10, 30, YELLOW);
            DrawText("3 - Hard", SCREEN_WIDTH / 2 - 50, SCREEN_HEIGHT / 2 + 50, 30, RED);
            DrawText("Press B to go back", SCREEN_WIDTH / 2 - 100, SCREEN_HEIGHT / 2 + 100, 20, GRAY);

        } else {
            for (int i = 0; i < NUM_PIPES; i++) {
                DrawRectangle(pipes[i].x, 0, PIPE_WIDTH, pipes[i].gapY, DARKGREEN);
                DrawRectangle(pipes[i].x, pipes[i].gapY + GAP_HEIGHT, PIPE_WIDTH, SCREEN_HEIGHT - pipes[i].gapY - GAP_HEIGHT, DARKGREEN);
            }

            DrawCircle(SCREEN_WIDTH / 2, birdY, 20, ORANGE);
            DrawText(TextFormat("Score: %d", score), 10, 10, 30, DARKGRAY);

            if (state == GAME_OVER) {
                DrawText("GAME OVER", SCREEN_WIDTH / 2 - 100, SCREEN_HEIGHT / 2 - 20, 40, RED);
                DrawText("Press R to Restart", SCREEN_WIDTH / 2 - 100, SCREEN_HEIGHT / 2 + 30, 20, GRAY);
                if (IsKeyPressed(KEY_R)) {
                    state = MENU;
                }
            }
        }

        EndDrawing();
    }

    UnloadSound(jumpSound);
    UnloadSound(pointSound);
    UnloadSound(gameOverSound);

     
    UnloadTexture(menuBackground);

    CloseAudioDevice();
    CloseWindow();

    return 0;
}