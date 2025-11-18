#include <iostream>
#include <raylib.h>

using namespace std;

Color green = {173, 204, 96, 255};
Color darkGreen = {43, 51, 24, 255};

int main()
{
    const int screenWidth = 1024;
    const int screenHeight = 768;

    InitWindow(screenWidth, screenHeight, "Go and Explore");

    SetTargetFPS(60);

    // Game loop
    while (!WindowShouldClose())
    {
        BeginDrawing(); // Creates our drawing canvas so we can draw to the screen

        ClearBackground(darkGreen);

        DrawText("Go and Explore - C++ with Raylib", 190, 200, 20, green);

        EndDrawing(); // Ends our drawing canvas
    }

    CloseWindow();

    return 0;
}