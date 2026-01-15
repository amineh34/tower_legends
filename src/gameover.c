#include "raylib.h"
#include "gameover.h"
#include "game.h"
#include "player.h"
#include "start.h"
#include <stddef.h>
#include <stdio.h>

#include "arrow.h"
#include "menu.h"
#include "wave.h"


extern GameState gameState;

//messages qui vont indiquer lequel des deux joueurs à gagné
static const char* messageWinner = NULL;
static const char* messageLoser  = NULL;

void InitGameOver(){
    //On récupere les deux joueurs
    Player* p1 = GetPlayer1();
    Player* p2 = GetPlayer2();
    //On regarde lequel a gagné et on affiche le message
    if (!p1->isAlive){
        messageLoser=" JOUEUR 1 A PERDU! ";
        messageWinner=" JOUEUR 2 A GAGNE! ";
    }else if (!p2->isAlive){
        messageLoser=" JOUEUR 2 A PERDU! ";
        messageWinner=" JOUEUR 1 A GAGNE! ";
    }
}

//intéractions avec le gameover
void UpdateGameOver(){
    //si on appuye sur ENTER on reviens sur le menu
    if (IsKeyPressed(KEY_ENTER)){
        gameState= STATE_MENU; // Retour à la case départ
        // On remet tout à zéro pour une nouvelle partie
        ResetPlayer(GetPlayer1());
        ResetPlayer(GetPlayer2());
        ResetWave();
        InitGame();
        return;
    }
    //si on appuye sur X on quitte le jeu
    if (IsKeyPressed(KEY_X)){
        printf("coucou");
        UnloadEnemyTextures();
        UnloadArrows();
        CleanupMenu();
        CloseAudioDevice();
        CloseWindow();
        CloseWindow();
    }
}

//dessin de l'interface gameover
void DrawGameOver() {
    //messages affichés à l'écran
    ClearBackground(BLACK);
    DrawText("GAME OVER", 420, 100, 80, RED);
    DrawText(messageLoser, 380, 250, 50, RED);
    DrawText(messageWinner, 380, 330, 50, GREEN);

    // Instructions de navigation
    DrawText("Appuie sur ENTER pour revenir au menu", 280, 500, 30, WHITE);
    DrawText("Appuie sur X pour quitter", 430, 550, 30, WHITE);
}