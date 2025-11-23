#ifndef MENU_H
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
MenuState GetCurrentMenuState();

#endif