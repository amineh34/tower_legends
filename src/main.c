#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "../raygui.h"

#include "menu.h"

#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 800

typedef enum {
    STATE_MENU,
    STATE_GAME
} GameState;

GameState gameState = STATE_MENU;
void StartGame(void);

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

    BeginDrawing();

    if (gameState == STATE_MENU) {
        UpdateMenu();
        DrawMenu();
    }
    else if (gameState == STATE_GAME) {
        ClearBackground(BLACK);
        DrawText("LE JEU COMMENCE !", 400, 350, 40, GREEN);
    }

    // → CETTE PARTIE, TU LA GARDES
    Vector2 mousePos = GetMousePosition();
    DrawTexture(cursorTex, mousePos.x, mousePos.y, WHITE);

    EndDrawing();
}

    
    CleanupMenu();
    CloseAudioDevice();
    CloseWindow();
    return 0;
}

void StartGame() {
    extern GameState gameState;
    gameState = STATE_GAME;
    TraceLog(LOG_INFO, "Passage au jeu !");
}
