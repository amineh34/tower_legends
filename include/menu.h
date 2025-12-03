#ifndef MENU_H // verification de la macro si il existe deja
#define MENU_H

#include "raylib.h"

typedef enum {
    MENU_MAIN,
    MENU_OPTIONS,
    MENU_CREDITS
} MenuState;

void InitMenu();
void UpdateMenu();
void DrawMenu();
void CleanupMenu();     // Nouvelle fonction pour libérer les ressources
MenuState GetCurrentMenuState();
// Volume général de la musique (0.0f..1.0f)
extern float sliderMusicVol; // extern pour que la variable soit acccessible dans game.c et pas que ce soit une simple copie


#endif