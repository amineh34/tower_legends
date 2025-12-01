#include <raylib.h>
#include "game.h"
#include "enemy.h"

static bool gameInitialized = false;

static Texture2D mapTexture;
static bool mapLoaded = false;

static Texture2D iconTexture;
static bool iconLoaded = false;

static Texture2D iconJ1Texture;
static bool iconJ1Loaded = false;

static Texture2D iconJ2Texture;
static bool iconJ2Loaded = false;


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
    // icon des joueurs
    iconTexture = LoadTexture("assets/textures/icon.png");
    iconLoaded = (iconTexture.id > 0);
    if (iconLoaded) {
        TraceLog(LOG_INFO, "Icone chargee !");
    } else {
        TraceLog(LOG_ERROR, "Impossible de charger l'icone !");
    }
    // Image icone joueur 1
    iconJ1Texture = LoadTexture("assets/textures/iconJ1.png");
    iconJ1Loaded = (iconJ1Texture.id > 0);
    if (iconJ1Loaded) {
        TraceLog(LOG_INFO, "Icone joueur 1 chargee !");
    } else {
        TraceLog(LOG_ERROR, "Impossible de charger l'icone joueur 1 !");
    }

    // Image icone joueur 2
    iconJ2Texture = LoadTexture("assets/textures/iconJ2.png");
    iconJ2Loaded = (iconJ2Texture.id > 0);
    if (iconJ2Loaded) {
        TraceLog(LOG_INFO, "Icone joueur 2 chargee !");
    } else {
        TraceLog(LOG_ERROR, "Impossible de charger l'icone joueur 2 !");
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

    if (iconLoaded) {
        DrawTexturePro(
            iconTexture,
            (Rectangle){0, 0, iconTexture.width, iconTexture.height},
            (Rectangle){-100, -35, iconTexture.width * 1.2, iconTexture.height * 1.2}, 
            (Vector2){0, 0}, 
            0.0f, 
            WHITE
        );
        DrawTexturePro(
            iconTexture,
            (Rectangle){0, 0, iconTexture.width, iconTexture.height},
            (Rectangle){1070, -35, iconTexture.width * 1.2, iconTexture.height * 1.2}, 
            (Vector2){0, 0}, 
            0.0f, 
            WHITE
        );
    }
    if (iconJ1Loaded) {
        DrawTexturePro(
            iconJ1Texture,
            (Rectangle){500, 500, iconJ1Texture.width, iconJ1Texture.height},
            (Rectangle){3, 20, iconJ1Texture.width * 0.2, iconJ1Texture.height * 0.2 }, // redimensionner de 20%
            (Vector2){0, 0}, 
            0.0f, 
            WHITE
        );
    }
    if (iconJ2Loaded) {
        DrawTexturePro(
            iconJ2Texture,
            (Rectangle){0, 0, -iconJ2Texture.width, iconJ2Texture.height},
            (Rectangle){1170, 20, iconJ2Texture.width * 0.2, iconJ2Texture.height * 0.2 }, // redimensionner de 20%
            (Vector2){0, 0}, 
            0.0f, 
            WHITE
        );
    }
}

void CleanupGame(void) {
     if (mapLoaded) {
        UnloadTexture(mapTexture);
        mapLoaded = false;
    }
    if (iconLoaded) {
        UnloadTexture(iconTexture);
        iconLoaded = false;
    }
    if (iconJ1Loaded) {
        UnloadTexture(iconJ1Texture);
        iconJ1Loaded = false;
    }
    if (iconJ2Loaded) {
        UnloadTexture(iconJ2Texture);
        iconJ2Loaded = false;
    }
    // Libère toutes les ressources du jeu
    TraceLog(LOG_INFO, "Game cleaned up !");
}
