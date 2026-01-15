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

    // Charge l'image du curseur de la souris personnalisé
    Image cursorImg = LoadImage("assets/textures/cursor.png");
    Texture2D cursorTex = LoadTextureFromImage(cursorImg);
    UnloadImage(cursorImg);

    // On cache le curseur natif de Windows
    HideCursor();
   

    
    
    // Initialiser le menu
    InitMenu();
    
    while (!WindowShouldClose()) {

    BeginDrawing();

    // -- LA MACHINE À ÉTATS --
    if (gameState == STATE_MENU) {
        UpdateMenu(); // Logique du menu
        DrawMenu();   // Affichage du menu
    }
    else if (gameState == STATE_GAME) {
        UpdateGame(); // Logique du jeu
        DrawGame();   // Affichage du jeu
        Enemy_Draw(); // Affichage des ennemis (wave.c)
        DrawArrows(); // Affichage des flèches (arrow.c)
    }
    else if (gameState == STATE_GAME_OVER) {
        UpdateGameOver();
        DrawGameOver();
        gameState == STATE_MENU; // Petite sécurité
    }


    // → DESSIN DU CURSEUR PAR DESSUS TOUT
    Vector2 mousePos = GetMousePosition();
    DrawTexture(cursorTex, mousePos.x, mousePos.y, WHITE);

    EndDrawing();
}

    
    CleanupMenu();
    CloseAudioDevice();
    CloseWindow();
    return 0;
}