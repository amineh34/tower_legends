#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "../raygui.h"

#include "menu.h"

#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 800


int main() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Tower Defense PVP");
    InitAudioDevice();
    SetTargetFPS(60);

    
    
    // Initialiser le menu
    InitMenu();
    
    while (!WindowShouldClose()) {
        // Update
        UpdateMenu();
        
        // Draw
        BeginDrawing();
        DrawMenu();
        EndDrawing();
    }
    
    CleanupMenu();
    CloseAudioDevice();
    CloseWindow();
    return 0;
}