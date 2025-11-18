#include <iostream>
// #include <raylib.h>
#include "raylib.h"

using namespace std;

Color green = {173, 204, 96, 255};
Color darkGreen = {43, 51, 24, 255};

int main()
{
    const int screenWidth = 1024;
    const int screenHeight = 768;

    InitWindow(screenWidth, screenHeight, "Go and Explore");

    Texture2D planet1 = LoadTexture("../resources/planets/planet01.png");
    // Use whole image as source
    int imgWidth = planet1.width;
    int imgHeight = planet1.height;
    Rectangle sourceRec = {0.0f, 0.0f, (float)imgWidth, (float)imgHeight};
    // Scale the image down (change scale as needed)
    float scale = 0.2f;
    // place at bottom-left (x = screenHeight + imageHeight*scale, y = screenHeight - imageHeight*scale)
    Rectangle destRec = {0.0f + (float)imgHeight * scale, screenHeight - (float)imgHeight * scale, (float)imgWidth * scale, (float)imgHeight * scale};
    // Rectangle destRec = {screenWidth / 2.0f - (imgWidth * scale) / 2.0f, screenHeight / 2.0f - (imgHeight * scale) / 2.0f, (float)imgWidth * scale, (float)imgHeight * scale};
    // Origin at center of destination for proper rotation
    Vector2 origin = {destRec.width / 2.0f, destRec.height / 2.0f};
    float rotation = 0.0f;

    Texture2D background = LoadTexture("../resources/backgrounds/darkPurple.png");

    Rectangle bgRec = {0.0f, 0.0f, (float)background.width, (float)background.height};
    Rectangle bgDestRec = {0.0f, 0.0f, (float)screenWidth, (float)screenHeight};
    Vector2 bgOrigin = {0.0f, 0.0f};

    DrawTexturePro(background, bgRec, bgDestRec, bgOrigin, 0.0f, WHITE);

    SetTargetFPS(60);

    // Game loop
    while (!WindowShouldClose())
    {
        rotation += 0.5f;

        BeginDrawing(); // Creates our drawing canvas so we can draw to the screen

        DrawTexturePro(planet1, sourceRec, destRec, origin, rotation, WHITE);

        // DrawLine((int)destRec.x, 0, (int)destRec.x, screenHeight, GRAY);
        // DrawLine(0, (int)destRec.y, screenWidth, (int)destRec.y, GRAY);

        // ClearBackground(RAYWHITE);
        // ClearBackground(darkGreen);
        DrawText("Go and Explore - C++ with Raylib", 350, 10, 20, PURPLE);

        EndDrawing(); // Ends our drawing canvas
    }

    CloseWindow();

    return 0;
}