#include <iostream>
// #include <raylib.h>
#include "raylib.h"
#include <cmath> // added for cosf/sinf

using namespace std;

Color green = {173, 204, 96, 255};
Color darkGreen = {43, 51, 24, 255};

int main()
{
    int fontSize = 20;

    // const int screenWidth = 1024;
    // const int screenHeight = 768;
    const int screenWidth = 1600;
    const int screenHeight = 900;

    InitWindow(screenWidth, screenHeight, "Go and Explore");

    // --- Planet 1 (bottom left) setup ---
    Texture2D planet1 = LoadTexture("../resources/planets/planet01.png");
    // Use whole image as source
    int planet1ImageWidth = planet1.width;
    int planet1ImageHeight = planet1.height;
    Rectangle source1Rec = {0.0f, 0.0f, (float)planet1ImageWidth, (float)planet1ImageHeight};
    // Scale the image down (change scale as needed)
    float scale1 = 0.2f;
    // place at bottom-left (x = screenHeight + imageHeight*scale1, y = screenHeight - imageHeight*scale1)
    Rectangle dest1Rec = {0.0f + (float)planet1ImageHeight * scale1, screenHeight - (float)planet1ImageHeight * scale1, (float)planet1ImageWidth * scale1, (float)planet1ImageHeight * scale1};
    // Rectangle dest1Rec = {screenWidth / 2.0f - (planet1ImageWidth * scale1) / 2.0f, screenHeight / 2.0f - (planet1ImageHeight * scale1) / 2.0f, (float)planet1ImageWidth * scale1, (float)planet1ImageHeight * scale1};
    // Origin at center of destination for proper rotation
    Vector2 origin1 = {dest1Rec.width / 2.0f, dest1Rec.height / 2.0f};
    float planet1Rotation = 0.0f;

    // --- Planet 2 (bottom right) setup ---
    Texture2D planet2 = LoadTexture("../resources/planets/planet02.png");
    // Use whole image as source
    int planet2ImageWidth = planet2.width;
    int planet2ImageHeight = planet2.height;
    Rectangle source2Rec = {0.0f, 0.0f, (float)planet2ImageWidth, (float)planet2ImageHeight};
    // Scale the image down (change scale as needed)
    float scale2 = 0.1f;
    // place at bottom-left (x = screenHeight + imageHeight*scale, y = screenHeight - imageHeight*scale)
    Rectangle dest2Rec = {0.0f + (float)planet2ImageHeight * scale2 + 700, screenHeight - (float)planet2ImageHeight * scale2, (float)planet2ImageWidth * scale2, (float)planet2ImageHeight * scale2};
    // Rectangle dest2Rec = {screenWidth / 2.0f - (planet2ImageWidth * scale) / 2.0f, screenHeight / 2.0f - (planet2ImageHeight * scale) / 2.0f, (float)planet2ImageWidth * scale, (float)planet2ImageHeight * scale};
    // Origin at center of destination for proper rotation
    Vector2 origin2 = {dest1Rec.width / 2.0f, dest2Rec.height / 2.0f};
    float planet2Rotation = 0.0f;

    // --- Planet 3 (top right) setup ---
    Texture2D planet3 = LoadTexture("../resources/planets/planet03.png");
    // Use whole image as source
    int planet3ImageWidth = planet3.width;
    int planet3ImageHeight = planet3.height;
    Rectangle source3Rec = {0.0f, 0.0f, (float)planet3ImageWidth, (float)planet3ImageHeight};
    // Scale the image down (change scale as needed)
    float scale3 = 0.3f;
    // place at bottom-left (x = screenHeight + imageHeight*scale, y = screenHeight - imageHeight*scale)
    Rectangle dest3Rec = {0.0f + (float)planet3ImageHeight * scale3 + 900, screenHeight - (float)planet3ImageHeight * scale3 - 250, (float)planet3ImageWidth * scale3, (float)planet3ImageHeight * scale3};
    // Rectangle dest3Rec = {screenWidth / 2.0f - (planet3ImageWidth * scale) / 2.0f, screenHeight / 2.0f - (planet3ImageHeight * scale) / 2.0f, (float)planet3ImageWidth * scale, (float)planet3ImageHeight * scale};
    // Origin at center of destination for proper rotation
    Vector2 origin3 = {dest3Rec.width / 2.0f, dest3Rec.height / 2.0f};
    float planet3Rotation = 0.0f;

    // --- Ship setup: this ship starts with orbiting the planet 1 ---
    Texture2D ship = LoadTexture("../resources/png/playerShip1_red.png");
    int shipW = ship.width;
    int shipH = ship.height;
    Rectangle shipSrc = {0.0f, 0.0f, (float)shipW, (float)shipH};                          // Use whole image
    float shipScale = 0.3f;                                                                // On-screen size fraction
    Rectangle shipDest = {0.0f, 0.0f, (float)shipW * shipScale, (float)shipH * shipScale}; // Position will be set in game loop
    Vector2 shipOrigin = {shipDest.width / 2.0f, shipDest.height / 2.0f};
    float orbitAngle = 0.0f;                  // Degrees
    float orbitSpeed = 1.5f;                  // Degrees per frame (rotation speed)
    float orbitRadius = dest1Rec.width * .5f; // Distance from the center of the planet

    // --- Background setup ---
    Texture2D background = LoadTexture("../resources/backgrounds/darkPurple.png");

    Rectangle bgRec = {0.0f, 0.0f, (float)background.width, (float)background.height};
    Rectangle bgDestRec = {0.0f, 0.0f, (float)screenWidth, (float)screenHeight};
    Vector2 bgOrigin = {0.0f, 0.0f};

    DrawTexturePro(background, bgRec, bgDestRec, bgOrigin, 0.0f, WHITE);

    SetTargetFPS(60);

    // Game loop
    while (!WindowShouldClose())
    {
        planet1Rotation += 0.2f;
        planet2Rotation += 0.8f;
        planet3Rotation -= 0.5f;
        orbitAngle += orbitSpeed;

        BeginDrawing();
        ClearBackground(BLACK);

        DrawTexturePro(background, bgRec, bgDestRec, bgOrigin, 0.0f, WHITE);
        DrawTexturePro(planet1, source1Rec, dest1Rec, origin1, planet1Rotation, WHITE);
        DrawTexturePro(planet2, source2Rec, dest2Rec, origin2, planet2Rotation, WHITE);
        DrawTexturePro(planet3, source3Rec, dest3Rec, origin3, planet3Rotation, WHITE);

        // Draw crosshair lines
        DrawLine((int)dest1Rec.x, 0, (int)dest1Rec.x, screenHeight, GRAY);
        DrawLine(0, (int)dest1Rec.y, screenWidth, (int)dest1Rec.y, GRAY);

        // Draw the ship
        float planetCenterX = dest1Rec.x + origin1.x;
        float planetCenterY = dest1Rec.y + origin1.y;

        float rad = orbitAngle * DEG2RAD;
        // float shipPosX = planetCenterX + cosf(rad) * orbitRadius;
        // float shipPosY = planetCenterY + sinf(rad) * orbitRadius;
        float shipPosX = dest1Rec.x + cosf(rad) * orbitRadius;
        float shipPosY = dest1Rec.y + sinf(rad) * orbitRadius;

        shipDest.x = shipPosX - shipOrigin.x;
        shipDest.y = shipPosY - shipOrigin.y;

        DrawTexturePro(ship, shipSrc, shipDest, shipOrigin, orbitAngle, WHITE);

        DrawText("Go and Explore - C++ with Raylib", screenWidth / 2 - MeasureText("Go and Explore - C++ with Raylib", fontSize) / 2, 10, fontSize, PURPLE);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}