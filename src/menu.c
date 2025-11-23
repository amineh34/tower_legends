#include "raylib.h"
#include "../raygui.h"
#include "menu.h"

static MenuState currentState = MENU_MAIN;
static bool startGame = false;

void InitMenu() {
    currentState = MENU_MAIN;
    startGame = false;
}

void UpdateMenu() {
    // La logique sera dans les boutons GuiButton
}

void DrawMenu() {
    ClearBackground(RAYWHITE);
    
    switch(currentState) {
        case MENU_MAIN:
        {
            // Titre
            DrawText("TOWER DEFENSE PVP", 380, 100, 60, DARKGRAY);
            DrawText("Affrontez-vous en 2 joueurs !", 450, 180, 25, GRAY);
            
            // Boutons
            if (GuiButton((Rectangle){ 440, 280, 400, 70 }, "JOUER")) {
                // TODO: Lancer le jeu
                TraceLog(LOG_INFO, "Bouton JOUER cliqué");
            }
            
            if (GuiButton((Rectangle){ 440, 370, 400, 70 }, "OPTIONS")) {
                currentState = MENU_OPTIONS;
            }
            
            if (GuiButton((Rectangle){ 440, 460, 400, 70 }, "CREDITS")) {
                currentState = MENU_CREDITS;
            }
            
            if (GuiButton((Rectangle){ 440, 550, 400, 70 }, "QUITTER")) {
                CloseWindow();
            }
            
        } break;
        
        case MENU_OPTIONS:
        {
            DrawText("OPTIONS", 520, 100, 50, DARKGRAY);
            
            DrawText("Volume musique:", 440, 250, 25, DARKGRAY);
            // TODO: Ajouter slider pour le volume
            
            DrawText("Volume effets:", 440, 320, 25, DARKGRAY);
            // TODO: Ajouter slider pour les effets
            
            if (GuiButton((Rectangle){ 440, 500, 400, 60 }, "RETOUR")) {
                currentState = MENU_MAIN;
            }
            
        } break;
        
        case MENU_CREDITS:
        {
            DrawText("CREDITS", 520, 100, 50, DARKGRAY);
            
            DrawText("Développé avec Raylib", 480, 300, 25, DARKGRAY);
            DrawText("Votre nom ici", 540, 350, 25, DARKGRAY);
            
            if (GuiButton((Rectangle){ 440, 500, 400, 60 }, "RETOUR")) {
                currentState = MENU_MAIN;
            }
            
        } break;
    }
}

MenuState GetCurrentMenuState() {
    return currentState;
}