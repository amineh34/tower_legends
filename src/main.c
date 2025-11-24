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

    // Charge l'image du curseur de la souris
    Image cursorImg = LoadImage("assets/textures/cursor.png");
    Texture2D cursorTex = LoadTextureFromImage(cursorImg);
    UnloadImage(cursorImg);

    // On cache le curseur natif
    HideCursor();
   

    
    
    // Initialiser le menu
    InitMenu();
    
    while (!WindowShouldClose()) {
        // Update
        UpdateMenu();
        
        // Draw
        BeginDrawing();
        DrawMenu();

        // On dessine le curseur pour chaque frame de la position de la souris
        Vector2 mousePos = GetMousePosition();
        DrawTexture(cursorTex, mousePos.x, mousePos.y, WHITE);
        EndDrawing();
    }
    
    CleanupMenu();
    CloseAudioDevice();
    CloseWindow();
    return 0;
}