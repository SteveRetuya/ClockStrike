#include "ClockGame.h"

int main()
{
    InitWindow(800, 600, "ClockStrike - Game About Analog Clocks");
    SetTargetFPS(60);

    ClockGame game;

    while (!WindowShouldClose())
    {
        game.Update();
        BeginDrawing();
        ClearBackground(RAYWHITE);
        game.Draw();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}