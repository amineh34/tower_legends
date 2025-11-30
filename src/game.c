#include <raylib.h>
#include "game.h"
#include "enemy.h"

static bool gameInitialized = false;

static Texture2D mapTexture;
static bool mapLoaded = false;

void InitGame(void) {
    gameInitialized = true;
    mapTexture = LoadTexture("assets/map/mapv2.png");
    mapLoaded = (mapTexture.id > 0);
    if (mapLoaded) {
        TraceLog(LOG_INFO, "Map chargee !");
        InitManager(); // only once
    } else {
        TraceLog(LOG_ERROR, "Impossible de charger la map !");
    }
}

void UpdateGame(void) {
    // ... other game logic ...
    Enemy_Update();
}

void DrawGame(void) {
    if (mapLoaded) {
        DrawTexture(mapTexture, 0, 0, WHITE);
        InitManager();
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
