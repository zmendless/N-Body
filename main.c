#include "raylib.h"

int main()
{
    InitWindow(800, 800, "Window");

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        EndDrawing();
    }

    CloseWindow();
}