#include <arrow.h>
#include <raylib.h>
#include <wave.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdio.h>

#include "../include/wave.h"

// Dégâts de base selon le joueur (J1 ou J2).
// Note : Cette variable est modifiée depuis card_system.c quand on améliore les archers.
static int playerArrowDamage[2] = {25, 25};

static const char *arrowtexture = "assets/V1/arrow.png";
Texture2D texture;
const int tailletexture = 32;

// Tableau dynamique qui contiendra toutes les flèches en vol
Arrow *arrows;
Rectangle arrowhitbox;

static int max_arrow_count = 50; // Limite max de flèches simultanées pour éviter de surcharger

void LoadArrows() {
    texture = LoadTexture(arrowtexture);
}

void UnloadArrows() {
    UnloadTexture(texture);
}

// Petite utilitaire pour trouver une case vide dans le tableau
// Ça évite de devoir réallouer de la mémoire à chaque tir
int FindFreeArrow() {
    for (int i = 0; i<max_arrow_count;i++) {
        if (!arrows[i].state) { // Si state est faux, la flèche n'existe plus, on peut prendre la place
            return i;
        }
    }
    return -1; // Plus de place dispo
}

// Appelé par game.c au lancement
void InitArrows() {
    LoadArrows();
    arrows = (Arrow*)calloc(max_arrow_count,sizeof(Arrow));
}

// Fonction principale de tir.
// Elle est appelée depuis wave.c (par les ennemis) ou tower.c (par les tours archers)
void ShootArrow(Enemy *archer, Enemy *enemy) {
    int slot = FindFreeArrow();
    if (slot < 0) return; // Pas de place, tant pis, le tir part pas


    Arrow *arrow = &arrows[slot];
    memset(arrow,0,sizeof(Arrow)); // On nettoie la mémoire de l'ancienne flèche

    // Configuration du tir
    arrow->position.x = archer->position.x;
    arrow->position.y = archer->position.y;
    
    // Calcul de la trajectoire
    arrow->v0x = enemy->position.x - archer->position.x;
    // Le -10.0 ici c'est pour donner un petit effet de cloche (parabole)
    arrow->v0y = enemy->position.y - archer->position.y - 10.0;
    
    arrow->velocity = (Vector2){arrow->v0x,arrow->v0y};
    arrow->damage = playerArrowDamage[archer->player]; // Récupère les dégâts actuels du joueur
    arrow->texture = texture;
    arrow->target = enemy; // On garde la cible en mémoire
    arrow->state = true;   // La flèche est active
    arrow->timer = 0;
}

void DrawArrows() {
    for (int i = 0; i<max_arrow_count;i++) {
        Arrow *a = &arrows[i];
        if (a->state) {
            // Calcul de l'angle pour que la flèche pointe vers sa trajectoire
            a->angle = 90 - atan(a->velocity.x/ a->velocity.y)*RAD2DEG;
            
            Rectangle source  = (Rectangle){0,0,tailletexture,tailletexture};
            Rectangle dest = (Rectangle){a->position.x,a->position.y,50,50};
            // On dessine avec rotation
            DrawTexturePro(a->texture,source,dest,(Vector2){25,25},a->angle,WHITE);
        }
    }
}

// Mise à jour de la physique (appelé à chaque frame par game.c)
void UpdateArrows() {
    for (int i = 0; i<max_arrow_count;i++) {
        Arrow *a = &arrows[i];
        if (a->state) {
            a->timer+=GetFrameTime()/3;

            // On vérifie où est la cible
            Vector2 dir = { a->target->position.x - a->position.x, a->target->position.y - a->position.y };
            float distSq = dir.x * dir.x + dir.y * dir.y;

            float dist = sqrtf(distSq);

            // Si on est encore loin (> 10 pixels), on avance
            if (dist > 10.0f) {
                a->velocity.x = a->target->position.x - a->position.x;;
                a->velocity.y = a->target->position.y - a->position.y;
                // Déplacement simple basé sur le temps
                a->position.x += a->velocity.x * a->timer;
                a->position.y += a->velocity.y * a->timer;
            } else {
                // Boum : La cible est atteinte
                a->state = false; // On désactive la flèche
                // Appelle la fonction de dégâts dans wave.c
                Enemy_Damage(a->target, a->damage);
            }
        }
    }
}

// Fonction pour booster les dégâts (système d'upgrade des cartes)
void IncreaseArrowDamage(int playerID, int amount) {
    if (playerID >= 0 && playerID < 2) {
        playerArrowDamage[playerID] += amount;
    }
}