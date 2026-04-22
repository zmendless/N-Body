#include "raylib.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define ROWS 20 // x
#define COLS 20 // y

#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 800

#define MAP_STEP 10

#define PLAYER_SPEED 0.1
#define SENSITIVITY 0.05

#define FOV 1.7

#define RAY_STEP 0.001

#define RES 15

bool grid[ROWS][COLS];

float px = ROWS / 2;
float py = COLS / 2;
float pdir = 0.0f;

void createLevel() {
    for(int i = 0; i < ROWS; ++i) {
        grid[i][0]        = true;
        grid[i][COLS - 1] = true;
    }
    for(int i = 0; i < COLS; ++i) {
        grid[0][i]        = true;
        grid[ROWS - 1][i] = true;
    }

    for(int x = 0; x < COLS; ++x) {
        for(int y = 0; y < ROWS; ++y) {
            if(!(rand() % 5)) grid[x][y] = true;
        }
    }
}

void drawLevel() {
    for(int y = 0; y < COLS; ++y)  {
        for(int x = 0; x < ROWS; x++) {
            if(!grid[x][y]) { continue; }
            DrawRectangle(x * MAP_STEP, y * MAP_STEP, MAP_STEP, MAP_STEP, RED);
        }
    }

    DrawCircle(px * MAP_STEP, py * MAP_STEP, MAP_STEP / 2, BLUE);
}

float singleRay(float theta) {
    float rayDirX = sin(theta);
    float rayDirY = cos(theta);

    int mapX = (int)px;
    int mapY = (int)py;

    float deltaDistX = (rayDirX == 0) ? 1e30 : fabs(1.0f / rayDirX);
    float deltaDistY = (rayDirY == 0) ? 1e30 : fabs(1.0f / rayDirY);

    int stepX, stepY;
    float sideDistX, sideDistY;

    if (rayDirX < 0) {
        stepX = -1;
        sideDistX = (px - mapX) * deltaDistX;
    } else {
        stepX = 1;
        sideDistX = (mapX + 1.0f - px) * deltaDistX;
    }

    if (rayDirY < 0) {
        stepY = -1;
        sideDistY = (py - mapY) * deltaDistY;
    } else {
        stepY = 1;
        sideDistY = (mapY + 1.0f - py) * deltaDistY;
    }

    int hit = 0;
    int side;

    while (!hit) {
        if (sideDistX < sideDistY) {
            sideDistX += deltaDistX;
            mapX += stepX;
            side = 0;
        } else {
            sideDistY += deltaDistY;
            mapY += stepY;
            side = 1;
        }

        if (grid[mapX][mapY]) hit = 1;
    }

    float dist;
    if (side == 0)
        dist = sideDistX - deltaDistX;
    else
        dist = sideDistY - deltaDistY;

    return dist;
}

void raycast() {
    float theta = pdir - FOV/2;
    float step = FOV / (SCREEN_WIDTH / RES);
    for(int x = 0; x < SCREEN_WIDTH; x += RES) {
        float dist = SCREEN_HEIGHT / (singleRay(theta) * cos(theta - pdir));
        DrawRectangle(x, SCREEN_HEIGHT / 2 - dist / 2, RES, dist, BLACK);
        theta += step;
    }
}

void handleControls() {
    if (IsKeyDown(KEY_RIGHT)) pdir += SENSITIVITY;
    if (IsKeyDown(KEY_LEFT)) pdir -= SENSITIVITY;

    int sign = 0;

    if (IsKeyDown(KEY_UP)) {
        sign += 1;
    }
    if (IsKeyDown(KEY_DOWN)) {
        sign -= 1;
    }

    px += sign * sin(pdir) * PLAYER_SPEED;
    py += sign * cos(pdir) * PLAYER_SPEED;
}

int main()
{
    createLevel();

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Raycasting");

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {

        handleControls();

        BeginDrawing();
        ClearBackground(RAYWHITE);

        raycast();
        drawLevel();

        EndDrawing();
    }

    CloseWindow();
}