#include <stdio.h>
#include "raylib.h"

int main()
{
    const int WINDOW_WIDTH = 400;
    const int WINDOW_HEIGHT = 400;

    int velocity = 0;
    int pipeX = 400;
    int gapY = 120;
    int gapSize = 120;
    int pipeWidth = 50;

    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Flappy Bird - Test");
    SetTargetFPS(60);

    Vector2 birdPos = { 50, 50 };

    while(!WindowShouldClose())
    {
        // ----------------------------------------------------
        // 1. UPDATE LOGIC (Input, Movement, Position resets)
        // ----------------------------------------------------
        
        // Handle Input
        if(IsKeyPressed(KEY_SPACE)) {
            velocity = -200;
        }

        // Apply Gravity and Movement
        velocity += 500 * GetFrameTime();
        birdPos.y += velocity * GetFrameTime(); 
        pipeX -= 100 * GetFrameTime();

        // Wrap around pipes if they go offscreen
        if(pipeX < -pipeWidth)
        {
            pipeX = WINDOW_WIDTH;
            gapY = GetRandomValue(10, WINDOW_HEIGHT - 50 - gapSize); // Adjusted to keep bottom pipe in bounds
        }

        // NOW define the rectangles based on the brand new, updated positions
        Rectangle bird = { birdPos.x, birdPos.y, 50, 50 };
        Rectangle topPipe = { pipeX, 0, (float)pipeWidth, (float)gapY };
        Rectangle bottomPipe = { (float)pipeX, (float)(gapY + gapSize), (float)pipeWidth, (float)WINDOW_HEIGHT };

        // ----------------------------------------------------
        // 2. COLLISION DETECTION (Check BOTH pipes)
        // ----------------------------------------------------
        if (CheckCollisionRecs(bird, topPipe) || CheckCollisionRecs(bird, bottomPipe)) {
            //printf("COLLISION!!!!\n"); 
            //DrawText("GAME OVER!", GetScreenWidth() / 2 - 50, GetScreenHeight() / 2,25, GRAY);
            break;
            // You can add logic here to reset the game or set a 'gameOver' flag
        }

        // ----------------------------------------------------
        // 3. DRAWING (Just rendering, no logical updates here)
        // ----------------------------------------------------
        BeginDrawing();
        ClearBackground(RED);

        DrawRectangleRec(bird, BLACK); 
        DrawRectangleRec(topPipe, GREEN);
        DrawRectangleRec(bottomPipe, GREEN);

        DrawFPS(10, 10);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}