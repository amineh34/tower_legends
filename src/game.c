#include <raylib.h>
#include "game.h"
#include "enemy.h"
#include "player.h"

static bool gameInitialized = false;

static Texture2D mapTexture;
static bool mapLoaded = false;
static Player player1;
static Player player2;
static bool playersInitialized = false;

void InitGame(void) {
    gameInitialized = true;
    mapTexture = LoadTexture("assets/map/mapv2.png");
    mapLoaded = (mapTexture.id > 0);
    if (mapLoaded) {
        TraceLog(LOG_INFO, "Map chargee !");
        InitManager(); // only once

        if(!playersInitialized){
            player1 = InitPlayer(PLAYER_1);
            player2 = InitPlayer(PLAYER_2);
            playersInitialized = true;

            Enemy_SetPlayer(&player1);

            TraceLog(LOG_INFO,"Joueurs initialises avec systeme d'economie !");
        }
    } 
    else {
        TraceLog(LOG_ERROR, "Impossible de charger la map !");
    }
}

void UpdateGame(void) {
    // ... other game logic ...
    Enemy_Update();

    if(playersInitialized){
        float deltaTime = GetFrameTime();
        UpdatePlayerTowers(&player1, deltaTime);
        UpdatePlayerTowers(&player2, deltaTime);
        CheckDestroyedTowers(&player1);
        CheckDestroyedTowers(&player2);
    }
}

void DrawGame(void) {
    if (mapLoaded) {
        DrawTexture(mapTexture, 0, 0, WHITE);
        InitManager();

        if(playersInitialized){
            DrawPlayerHUD(&player1, (Vector2){20, 20});
            DrawPlayerHUD(&player1, (Vector2){1050, 20});
            DrawPlayerTowers(&player1);
            DrawPlayerTowers(&player2);
        }
    } else {
        ClearBackground(RED); // fond rouge si map non chargée
        DrawText("ERREUR: map non chargee !", 100, 100, 30, BLACK);
    }
}

void CleanupGame(void) {
     if (mapLoaded) {
        UnloadTexture(mapTexture);
        mapLoaded = false;
    }
    // Libère toutes les ressources du jeu
    TraceLog(LOG_INFO, "Game cleaned up !");
}

Player* GetPlayer1(void){
    return &player1;
}

Player* GetPlayer2(void){
    return &player2;
}