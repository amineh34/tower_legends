#include "raylib.h"
#include "game.h"
#include "start.h"
#include "wave.h"
#include "gameover.h"

#define RAYGUI_IMPLEMENTATION
#include "arrow.h"
#include "../raygui.h"

#include "menu.h"

#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 800


GameState gameState = STATE_MENU;
void StartGame(void) {
    extern GameState gameState;
    gameState = STATE_GAME;
    InitGame();   // Appelle game.c
}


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
        UpdateGame();
        DrawGame();
        Enemy_Draw();
        DrawArrows();
    }
    else if (gameState == STATE_GAME_OVER) {
        UpdateGameOver();
        DrawGameOver();
        gameState == STATE_MENU;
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


