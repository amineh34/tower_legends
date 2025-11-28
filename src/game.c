#include <raylib.h>
#include "game.h"

static bool gameInitialized = false;

void InitGame(void) {
    gameInitialized = true;

    // Ici tu chargeras ta map, tes textures, tes unités, etc.
    TraceLog(LOG_INFO, "Game initialized!");
}

void UpdateGame(void) {
    // Mécanique du jeu (déplacements, tirs, tours, ennemis, collisions...)
}

void DrawGame(void) {
    ClearBackground(DARKGREEN);

    // Exemple provisoire
    DrawText("JEU EN COURS : MAP + GAMEPLAY ICI", 200, 350, 30, YELLOW);
}

void CleanupGame(void) {
    // Libère toutes les ressources du jeu
    TraceLog(LOG_INFO, "Game cleaned up !");
}
