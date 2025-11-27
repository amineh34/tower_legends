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
// J'ai mit ici DrawPixelButton on l'a réutilisera directement dans le jeu
bool DrawPixelButton(Rectangle bounds, const char* text, int fontSize);


#endif