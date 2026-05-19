// ============================================================
//  main.cpp
//  Entry point.  Demonstrates:
//    1. GameObjectFactory creating objects by string type
//    2. Strict separation of Update() (logic) and Draw() (UI)
//       in the game loop
// ============================================================

#include "raylib.h"
#include <vector>
#include <memory>     // std::unique_ptr
#include <string>

#include "GameObject.h"
#include "GameObjectFactory.h"

// ---------------------------------------------------------------
// Helper: wraps raw factory pointer in a unique_ptr safely
// ---------------------------------------------------------------
static std::unique_ptr<GameObject> MakeObject(const std::string& type,
                                               float x, float y)
{
    GameObject* ptr = GameObjectFactory::CreateObject(type, x, y);
    return std::unique_ptr<GameObject>(ptr);   // nullptr if unknown type
}

// ---------------------------------------------------------------
int main()
{
    // ----- Window setup ----------------------------------------
    const int SCREEN_W = 800;
    const int SCREEN_H = 600;

    InitWindow(SCREEN_W, SCREEN_H, "OOP Raylib Demo  |  WASD to move");
    SetTargetFPS(60);

    // ----- Create game objects via Factory --------------------
    //
    //  All objects are owned by unique_ptrs stored in a vector.
    //  The rest of the game loop is completely type-agnostic;
    //  it only calls Update() and Draw() through the base pointer.

    std::vector<std::unique_ptr<GameObject>> objects;

    // Player — spawned at the centre of the screen
    objects.push_back(MakeObject("player",    400.0f, 300.0f));

    // Several static props scattered around the level
    objects.push_back(MakeObject("simpleprop", 100.0f,  80.0f));
    objects.push_back(MakeObject("simpleprop", 580.0f, 120.0f));
    objects.push_back(MakeObject("simpleprop", 300.0f, 440.0f));
    objects.push_back(MakeObject("simpleprop", 650.0f, 400.0f));
    objects.push_back(MakeObject("simpleprop",  80.0f, 470.0f));

    // ===== Game Loop ==========================================
    while (!WindowShouldClose())
    {
        // ---- UPDATE PHASE (Data / Logic duty) ----------------
        //  All state mutation happens here, before any drawing.
        for (auto& obj : objects)
        {
            obj->Update();
        }

        // ---- DRAW PHASE (UI duty) ----------------------------
        //  No game state may be changed inside this block.
        BeginDrawing();
        {
            ClearBackground({ 18, 20, 30, 255 });   // Dark navy background

            // Draw a subtle grid to give the scene some depth
            for (int gx = 0; gx < SCREEN_W; gx += 40)
                DrawLine(gx, 0, gx, SCREEN_H, { 255, 255, 255, 12 });
            for (int gy = 0; gy < SCREEN_H; gy += 40)
                DrawLine(0, gy, SCREEN_W, gy, { 255, 255, 255, 12 });

            // Draw all game objects
            for (auto& obj : objects)
            {
                obj->Draw();
            }

            // HUD overlay
            DrawRectangle(0, 0, SCREEN_W, 28, { 0, 0, 0, 160 });
            DrawText("OOP Raylib Demo",       8,  7, 14, RAYWHITE);
            DrawText("Move: W A S D",       200,  7, 14, SKYBLUE);
            DrawText("ESC to quit",         600,  7, 14, GRAY);
            DrawFPS(SCREEN_W - 80, SCREEN_H - 22);
        }
        EndDrawing();
    }
    // ===== End Game Loop ======================================

    // unique_ptrs clean up automatically — no manual delete needed
    CloseWindow();
    return 0;
}
