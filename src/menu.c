#include "raylib.h"
#include "../raygui.h"
#include "menu.h"
#include "game.h"
#include "start.h"
#include "wave.h"
#include <stddef.h> //pour le NULL

static MenuState currentState = MENU_MAIN;
static Music menuMusic; // Musique du menu
static bool musicLoaded = false;

// Variable pour les sliders du son et de la musique
// Note: sliderMusicVol est partagé avec game.c pour garder le volume constant
float sliderMusicVol = 0.2f; 
static float sliderSoundVol = 0.6f;

// Textures
static Texture2D background;
static Texture2D buttonNormal;
static Texture2D buttonHover;
static Texture2D logo;
static bool texturesLoaded = false;
static Texture2D runSprite;
static Texture2D jumpSprite;

// variable liée au personnage animé
static int frameRunning = 0;
static int frameJumping = 0;
static int direction = 1; // 1 = droite, -1 = gauche
static float speed = 4.0f;
static float scale = 4.0f; // facteur d'agrandissement

static Rectangle frameRecRun;
static Rectangle frameRecJump;

static float playerX = 0;
static float playerY = 450;
static bool isJumping = false;
static float jumpVelocity = 0;

// Position de la souris pour détecter le hover
static Vector2 mousePos;

void InitMenu() { // initialise tous les elements du menu
    currentState = MENU_MAIN;
    sliderMusicVol = 0.2f;
    sliderSoundVol = 0.6f;

    //Charger les textures
    background = LoadTexture("assets/textures/background.jpg");
    buttonNormal = LoadTexture("assets/textures/button_normal.png");
    buttonHover = LoadTexture("assets/textures/button_hover.png");
    logo = LoadTexture("assets/textures/Logo.PNG");
    runSprite = LoadTexture("assets/textures/Running.png");
    jumpSprite = LoadTexture("assets/textures/Jumping.png");

    if (background.id > 0 && buttonNormal.id > 0) { // id représente l’identifiant OpenGL de la texture si > 0 alors texture chargée
        texturesLoaded = true;
        TraceLog(LOG_INFO, "Textures du menu chargée !");
    } else {
        TraceLog(LOG_INFO, "Certaines textures n'ont pas pu être chargées");

    }

    // definition des frames pour l'animation (spritesheet)
    frameRecRun = (Rectangle){0, 0, runSprite.width / 4, runSprite.height}; // frameRecRun vas correspondre a une case de 64 * 64 pixels de chaque mouvement
    frameRecJump = (Rectangle){0, 0, jumpSprite.width / 4, jumpSprite.height};
    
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
    mousePos = GetMousePosition();
    // ne deplacer le personnage que quand il ne saute pas (sinon il risque de voler)
    if (!isJumping) {
        playerX += speed * direction; // vitesse de déplacement du personnage
        // changement de direction aléatoire
        if (GetRandomValue(0, 400) == 1 && !isJumping) { // 1 chance sur 400 de changer de direction chaque frame
            direction *= -1; // inverser la direction
        }
    } else {
        playerX += speed * direction; // il se deplacer egalement en sautant
    }

        // Gestion de collision bord d'écran
    if (playerX <= 0 ) {
        playerX = 0;
        direction = 1; // rebondir vers la droite
    }

    if (playerX + frameRecRun.width * scale >= 1280) { 
        playerX = 1280 - frameRecRun.width * scale; // fait demi-tour une fois arriver au bout de la map
        direction = -1; // rebondir vers la gauche
    }

    // Mettre à jour l'animation du personnage
    if (!isJumping) {
        frameRunning++;
        if (frameRunning >6) { // changer d'animation toute les 6 frames
            frameRunning = 0; // on remet a 0 le compteur de frame destiné a changer l'animation
            frameRecRun.x += frameRecRun.width;
            if (frameRecRun.x >= runSprite.width) {
                frameRecRun.x = 0; // on remet revient a la 1ere image de l'animation pour faire boucler 
            }
        }
        /* Voici un cycle complet d'animation :
        x = 0   → Frame 1 (image) les conditions de changement de frame se font quand frameRunning > 6
        x = 64  → Frame 2(image)
        x = 128 → Frame 3
        ...
        */

        // declancher le saut random
        if (GetRandomValue(0, 200) == 1) { // 1 chance sur 200 de sauter chaque frame
            isJumping = true;
            jumpVelocity = -15.0f; // vitesse initiale du saut (négatif car y vers le bas = +)
            // reset jump animation frame
            frameRecJump.x = 0;
            frameJumping = 0;
        }
    } else {
        // animation de saut
        frameJumping++;
        if (frameJumping >5) {
            frameJumping = 0;
            frameRecJump.x += frameRecJump.width;
            if (frameRecJump.x >= jumpSprite.width) {
                frameRecJump.x = 0;
            }
        }
        // physique du saut (gravité)
        playerY += jumpVelocity;
        jumpVelocity += 1.0f; // gravité
        
        // atterrir
        if (playerY >= 450) {
            playerY = 450;
            isJumping = false;
            // reset jump frame
            frameRecJump.x = 0;
            frameJumping = 0;
        }
    }
}

            

//Fonction pour dessiner un bouton pixel art personnalisé
bool DrawPixelButton (Rectangle bounds, const char* text, int fontSize) {
    bool isHovered = CheckCollisionPointRec(mousePos, bounds); // verifie si la souris au dessus du rectangle du bouton
    bool isClicked = false;

    // Dessiner la texture du bouton
    if (texturesLoaded) {
        Texture2D currentTexture = isHovered ? buttonHover : buttonNormal; // change la texture si on passe sur le rectangle
        DrawTexturePro( // version avancée qui permet de redimensionner la texture
            currentTexture,
            (Rectangle){0, 0, (float)currentTexture.width, (float)currentTexture.height},
            bounds, // represente la zone rectangulaire du bouton 
            (Vector2){0, 0},
            0.0f, // pas de rotation
            WHITE
        );
    } else {
        //retomber si pas de texture (carré marron)
        Color buttonColor = isHovered ? BROWN : DARKBROWN;
        DrawRectangleRec(bounds, buttonColor);
        DrawRectangleLinesEx(bounds, 3, BEIGE);
    }

    // Dessiner le texte centré
    int textWidth = MeasureText(text, fontSize);
    Vector2 textPos = {
        bounds.x + (bounds.width - textWidth) / 2,
        bounds.y + (bounds.height - fontSize) / 2,
    };

    //Ombre du texte pour effet pixel art 
    DrawText(text, textPos.x + 2, textPos.y + 2, fontSize, BLACK);
    DrawText(text, textPos.x, textPos.y, fontSize, BEIGE);

    // vérifier le clic
    if (isHovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        isClicked = true;
    }

    return isClicked;
}

void DrawMenu() {

    // Dessiner le fond
    if (texturesLoaded && background.id > 0) {
        // Etirer le fond pour remplir l'écran
        DrawTexturePro(
            background,
            (Rectangle){0, 0, (float)background.width, (float)background.height},
            (Rectangle){0, 0, 1280, 800},
            (Vector2){0, 0},
            0.0f,
            WHITE
        );
    } else {
        // Fond par default tout bleu
        ClearBackground((Color){130, 200, 255, 255}); //fond bleu ciel
    }
    
    switch(currentState) {
        case MENU_MAIN:
        {
            // Logo ou titre 
            if (texturesLoaded && logo.id > 0) {
                DrawTexturePro(
                    logo,
                    (Rectangle){0, 0, (float)logo.width, (float)logo.height}, // source
                    (Rectangle){345, -50, 600, 390}, // redimensionner 
                    (Vector2){0, 0},
                    0.0f,
                    WHITE
                );
            } else {
                // Titre avec effet pixel art
                DrawText("Tower DEFENSE", 390, 92, 60, BLACK); // Ombre
                DrawText("Tower DEFENSE", 392, 90, 60, (Color){139, 69, 19, 255}); // Marron
                DrawText("PVP", 600, 162, 40, BLACK); // Ombre
                DrawText("PVP", 602, 160, 40, ORANGE);
            }
            // Dessiner le personnage animé
            if (!isJumping) {
                // mode course
                Rectangle dest = {
                    playerX,
                    playerY,
                    frameRecRun.width * scale,  // ← Toujours positif
                    frameRecRun.height * scale
                };
                //mettre l'effet miroir
                if (direction == -1) {
                    // inverser le sprit
                    Rectangle flippedSource = frameRecRun;
                    flippedSource.width = -flippedSource.width; // inverser la largeur pour effet miroir
                    DrawTexturePro(runSprite, flippedSource, dest, (Vector2){0, 0}, 0.0f, WHITE);
                } else {
                // Direction normale
                DrawTexturePro(runSprite, frameRecRun, dest, (Vector2){0,0}, 0.0f, WHITE);
            }
            } else {
                // mode saut 
                Rectangle dest = {
                    playerX,
                    playerY,
                    frameRecJump.width * scale,  // ← Toujours positif
                    frameRecJump.height * scale
                };

                // effet miroir pour le saut
                if (direction == -1) {
                    Rectangle flippedSource = frameRecJump;
                    flippedSource.width = -flippedSource.width; // inverser la largeur pour effet miroir
                    DrawTexturePro(jumpSprite, flippedSource, dest, (Vector2){0,0}, 0.0f, WHITE);
                } else {
                // Direction normale
                DrawTexturePro(jumpSprite, frameRecJump, dest, (Vector2){0,0}, 0.0f, WHITE);
            }
        }

            // Boutons
            if (DrawPixelButton((Rectangle){ 440, 280, 400, 70 }, "JOUER", 40)) {
                StartGame();
            }

            
            if (DrawPixelButton((Rectangle){ 440, 370, 400, 70 }, "OPTIONS", 40)) {
                currentState = MENU_OPTIONS;
            }
            
            if (DrawPixelButton((Rectangle){ 440, 460, 400, 70 }, "CREDITS", 40)) {
                currentState = MENU_CREDITS;
            }
            
            if (DrawPixelButton((Rectangle){ 440, 640, 400, 70 }, "QUITTER", 40)) {
                CloseWindow();
            }
            
        } break;
        
        case MENU_OPTIONS:
        {
            // Fond semi-transparent
            DrawRectangle(0, 0, 1280, 800, Fade(BLACK, 0.5f));
            DrawRectangle(340, 80, 600, 640, (Color){101, 67, 33, 255}); // Panel marron
            DrawRectangleLinesEx((Rectangle){340, 80, 600, 640}, 5, BEIGE);

            DrawText("OPTIONS", 520, 120, 50, BEIGE);
            
            // Gestion du volume de la musique 
            DrawText("Volume musique:", 380, 230, 30, BEIGE);
            DrawText(TextFormat("%.0f%%", sliderMusicVol * 100), 820, 275, 25, BEIGE);

            // Slider RayGui
            if(GuiSliderBar((Rectangle){380,275,400,30}, NULL, NULL, &sliderMusicVol, 0.0f, 1.0f))
            {
                if(musicLoaded){
                    SetMusicVolume(menuMusic, sliderMusicVol);
                }
            }
            
            // Gestion du volume des effets (sfx)
            DrawText("Volume effets:", 380, 350, 30, BEIGE);
            DrawText(TextFormat("%.0f%%", sliderSoundVol * 100), 820, 395, 25, BEIGE);

            GuiSliderBar((Rectangle){380,395,400,30}, NULL, NULL, &sliderSoundVol, 0, 1.0f);
            // Note: Pour l'instant pas d'effet sonores, ce sera pour plus tard 
            
            if (DrawPixelButton((Rectangle){ 440, 600, 400, 60 }, "RETOUR", 35)) {
                currentState = MENU_MAIN;
            }
            
        } break;
        
        case MENU_CREDITS:
        {
            DrawRectangle(0, 0, 1280, 800, Fade(BLACK, 0.5f));
            DrawRectangle(340, 80, 600, 640, (Color){101, 67, 33, 255});
            DrawRectangleLinesEx((Rectangle){340, 80, 600, 640}, 5, BEIGE);

            DrawText("CREDITS", 520, 120, 50, BEIGE);
            
            DrawText("Développé avec Raylib", 420, 175, 25, BEIGE);
            DrawText("Amine HALHALI", 420, 300, 25, BEIGE);
            DrawText("Anas IMARRIGHEN", 420, 350, 25, BEIGE);
            DrawText("Ismail TAAISSAT", 420, 400, 25, BEIGE);
            DrawText("Mohammed-Ibrahim BENHAMIDA", 420, 450, 25, BEIGE);
            DrawText("Sohaib AIT-LAMINE", 420, 500, 25, BEIGE);


            if (DrawPixelButton((Rectangle){ 440, 600, 400, 60 }, "RETOUR", 35)) {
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
    if (texturesLoaded) {
        UnloadTexture(background);
        UnloadTexture(buttonNormal);
        UnloadTexture(buttonHover);
        UnloadTexture(logo);
        UnloadTexture(runSprite);
        UnloadTexture(jumpSprite);
        UnloadEnemyTextures();  
        TraceLog(LOG_INFO, "Textures du menu libérées");
    }
    texturesLoaded = false;
    musicLoaded = false;
}

MenuState GetCurrentMenuState() {
    return currentState;
}