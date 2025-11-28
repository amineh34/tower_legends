#include <raylib.h>
#include "game.h"

static bool gameInitialized = false;

static Texture2D mapTexture;
static bool mapLoaded = false;

void InitGame(void) {
    gameInitialized = true;

    // Ici tu chargeras ta map, tes textures, tes unités, etc.
    TraceLog(LOG_INFO, "Game initialized!");

    // charger la map
    mapTexture = LoadTexture("assets/map/mapv2.png");
    mapLoaded = (mapTexture.id > 0);
    if (!mapLoaded) {
        TraceLog(LOG_ERROR, "Impossible de charger la map !");
    } else {
        TraceLog(LOG_INFO, "Map chargee !");
    }

    TraceLog(LOG_INFO, "Game initialized!");
}


void UpdateGame(void) {
    // Mécanique du jeu (déplacements, tirs, tours, ennemis, collisions...)
}

void DrawGame(void) {
    if (mapLoaded) {
        DrawTexture(mapTexture, 0, 0, WHITE);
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
