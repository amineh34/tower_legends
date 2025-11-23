#include "raylib.h"
#include "../raygui.h"
#include "menu.h"
#include <stddef.h> //pour le NULL

static MenuState currentState = MENU_MAIN;
static bool startGame = false;
static Music menuMusic; // Musique du menu
static bool musicLoaded = false;

// Variable pour les sliders du son et de la musique
static float sliderMusicVol = 0.8f;
static float sliderSoundVol = 0.6f;

void InitMenu() {
    currentState = MENU_MAIN;
    startGame = false;
    sliderMusicVol = 0.8f;
    sliderSoundVol = 0.8f;

    // charger et jouer la musique du menu
    menuMusic = LoadMusicStream("assets/sounds/OpeningTitles.mp3");

    if (menuMusic.frameCount > 0) {
        PlayMusicStream(menuMusic);
        SetMusicVolume(menuMusic, sliderMusicVol);
        musicLoaded = true;
        TraceLog(LOG_INFO, "Musique du menu chargée !");
    } else {
        TraceLog(LOG_ERROR, "Impossible de chargée la musique du menue !");
        musicLoaded = false;
    }
}

void UpdateMenu() {
    // Mettre à jour le stream audio
    if (musicLoaded){
        //On lance la musique
        UpdateMusicStream(menuMusic);
    }
}

void DrawMenu() {
    ClearBackground(RAYWHITE);
    
    switch(currentState) {
        case MENU_MAIN:
        {
            // Titre
            DrawText("TOWER DEFENSE", 380, 100, 60, DARKGRAY);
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
            
            // Gestion du volume de la musique 
            DrawText("Volume musique:", 440, 230, 25, DARKGRAY);
            DrawText(TextFormat("%.0f%%", sliderMusicVol * 100), 780, 270, 20, DARKGRAY);

            if(GuiSliderBar((Rectangle){440,270,300,30}, NULL, NULL, &sliderMusicVol, 0.0f, 1.0f))
            {
                if(musicLoaded){
                    SetMusicVolume(menuMusic, sliderMusicVol);
                }
            }
            
            // Gestion du volume des effets (sfx)
            DrawText("Volume effets:", 440, 340, 25, DARKGRAY);
            DrawText(TextFormat("%.0f%%", sliderSoundVol * 100), 780, 380, 20, DARKGRAY);

            GuiSliderBar((Rectangle){440,380,300,30}, NULL, NULL, &sliderSoundVol, 0, 1.0f);
            // Note: Pour l'instant pas d'effet sonores, ce sera pour plus tard 
            
            if (GuiButton((Rectangle){ 440, 500, 400, 60 }, "RETOUR")) {
                currentState = MENU_MAIN;
            }
            
        } break;
        
        case MENU_CREDITS:
        {
            DrawText("CREDITS", 480, 100, 50, DARKGRAY);
            
            DrawText("Développé avec Raylib", 480, 175, 25, DARKGRAY);
            DrawText("Amine HALHALI", 480, 225, 25, DARKGRAY);
            DrawText("Anas IMARRIGHEN", 480, 275, 25, DARKGRAY);
            DrawText("Ismail TAAISSAT", 480, 325, 25, DARKGRAY);
            DrawText("Mohammed-Ibrahim BENAHMIDA", 480, 375, 25, DARKGRAY);
            DrawText("Sohaib AIT-LAMINE", 480, 425, 25, DARKGRAY);


            if (GuiButton((Rectangle){ 440, 500, 400, 60 }, "RETOUR")) {
                currentState = MENU_MAIN;
            }
            
        } break;
    }
}

void CleanupMenu() {
    if (musicLoaded) {
        UnloadMusicStream(menuMusic);
        TraceLog(LOG_INFO, "Musique du menu libérée");
    }
}

MenuState GetCurrentMenuState() {
    return currentState;
}