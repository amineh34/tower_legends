#include "tower.h"
#include "game.h"
#include "player.h"
#include <stdio.h>
#include <string.h>

#include "wave.h"

//Les stats pour chaque type de tour
static const TowerStats towerStatsBase[TOWER_TYPE_COUNT] = {
    {
        .type = TOWER_KING,
        .name = "Tour du Roi",
        .cost = 0,
        .damage = 0.0f,
        .range = 0.0f,
        .fireRate = 0.0f, // temps a attendre entre 2 tirs
        .health = 500.0f,
        .maxHealth = 500.0f
    },
    {
        .type = TOWER_ARCHER,
        .name = "Tour Archer",
        .cost = 100,
        .damage = 8.0f,
        .range = 150.0f,
        .fireRate = 0.8f,
        .health = 100.0f,
        .maxHealth = 100.0f
    },
    {
        .type = TOWER_CANNON,
        .name = "Tour Cannon",
        .cost = 200,
        .damage = 25.0f,
        .range = 120.0f,
        .fireRate = 2.0f,
        .health = 150.0f,
        .maxHealth = 150.0f
    }
};

// fonction pour obtenir les stats du type d'une tour 
TowerStats GetTowerStats(TowerType type){
    if (type >= 0 && type < TOWER_TYPE_COUNT){
        return towerStatsBase[type];
    }
    return towerStatsBase[0];
}

//Obtenir le cout pour chaque type de tour
int GetTowerCost(TowerType type){
    return GetTowerStats(type).cost;
}

// initialisation de la tour et création sur la map
Tower CreateTower(TowerType type, Vector2 position, int owner, Texture2D texture){
    TowerStats stats = GetTowerStats(type);

    Tower tower = {0};
    tower.type = type;
    tower.position = position;
    tower.owner = owner;
    tower.active = true;
    tower.lastShot = 0.0f;
    tower.damage = stats.damage;
    tower.range = stats.range;
    tower.fireRate = stats.fireRate;
    tower.health = stats.health;
    tower.maxHealth = stats.maxHealth;
    tower.maxHealth = stats.maxHealth;
    tower.texture = texture;
    Vector2 pos_archer = (Vector2){position.x,position.y -50};
    if (type == TOWER_ARCHER)tower.archer_id = SpawnOneUnit(CARD_ARCHER-2,owner,pos_archer);
    return tower;
}

// les degats sur la tour qu'elle recoit
void DamageTower(Tower* tower, float damage){
    if (!tower ->active) return; // si la tour est détruite on sort directement de la fonction

    tower -> health -= damage;

    if (tower ->health <= 0) {
        tower -> health = 0;
        tower -> active = false;
        if (tower->type == TOWER_ARCHER)EnemyDie(Enemy_GetById(tower->archer_id));
        TraceLog(LOG_INFO, "Tour detruite");
    }
    // Si c'est la tour du roi, infliger des dégats aux vies du joueur
    if (tower->type == TOWER_KING) {
        Player* owner = (tower->owner == 0) ? GetPlayer1() : GetPlayer2();
        if (owner) {
            // Convertir en int la valeur des dégâts
            LoseLife(owner, (int)damage);
        }
    }
}

//mettre a jour le cooldown d'une tour 
void UpdateTower(Tower* tower, float deltaTime){
    if (!tower->active) return;
    tower -> lastShot += deltaTime;
}

// Dessiner la tour sur la map
void DrawTower(Tower* tower, Color tint) {
    if (!tower ->active) return;

    if (tower->type == TOWER_KING){
        Vector2 drawPos = {
            tower -> position.x -tower -> texture.width / 2, // la texture est centré sur la position de la tour
            tower->position.y -tower -> texture.height / 2
        };
        DrawTextureV(tower->texture,drawPos,tint);
    }else {
        if (tower ->texture.id > 0) {
           Rectangle src = { 0, 0, (float)tower->texture.width, (float)tower->texture.height };
           
           Rectangle dest ;
            if (tower->type == TOWER_ARCHER) { // Ajustement spécifique pour la Tour Archer
                dest = (Rectangle) { tower->position.x, tower->position.y, src.width*1.9, src.height*1.9 };
            } else {
                dest = (Rectangle) { tower->position.x, tower->position.y, src.width, src.height };
            }

            Vector2 origin = { dest.width / 2.0f, dest.height / 2.0f };
            DrawTexturePro(tower->texture, src, dest, origin, 0.0f, tint);
        } else {
            // si texture pas chargé on dessine un cercle
            float radius = tower->type == TOWER_KING ? 40 : 25; // verifie si le type c'est la tour de Roi a ce moment rayon de 40 sinon 25
            DrawCircleV(tower -> position, radius, tint);
            DrawCircleLines(tower -> position.x, tower -> position.y, radius, BLACK);
        }
    }
    //On dessine ici la texture

}

//Dessiner la barre de vie de la tour
// À mettre dans src/tower.c

void DrawTowerHealthBar(Tower* tower) {
    if (!tower->active) return;

    float healthPercent = tower->health / tower->maxHealth;
    float barWidth = 60.0f;
    float barHeight = 8.0f;
    float barX = 0;
    float barY = 0;

    // --- LOGIQUE DE POSITIONNEMENT ---
    
    // TOUR DU ROI
    if (tower->type == TOWER_KING) {
        barX = tower->position.x - barWidth / 2.0f;
        barY = tower->position.y - 130;
    }
    // si c'est une tour archer
    if (tower -> type == TOWER_ARCHER || tower -> type == TOWER_CANNON) {
        barX = (tower->position.x - barHeight - 22);
        barY = tower->position.y + barHeight;
    }// si c'est une tour canon
    if (tower -> type == TOWER_CANNON) {
        barX = (tower->position.x - barHeight - 27);
        barY = tower->position.y - barHeight *7;
    }


    // --- DESSIN ---
    DrawRectangle((int)barX, (int)barY, (int)barWidth, (int)barHeight, DARKGRAY);

    Color healthColor = GREEN;
    if (healthPercent < 0.3f) healthColor = RED;
    else if (healthPercent < 0.6f) healthColor = ORANGE;

    DrawRectangle((int)barX, (int)barY, (int)(barWidth * healthPercent), (int)barHeight, healthColor);
    DrawRectangleLines((int)barX, (int)barY, (int)barWidth, (int)barHeight, BLACK);
}

//Dessin de la range d'une tour 
void DrawTowerRange(Tower* tower, Color rangeColor) {
    if (!tower -> active || tower -> type == TOWER_KING) return;

    DrawCircleLines(tower->position.x, tower->position.y, tower->range, rangeColor); // contour du cercle 
    DrawCircle(tower->position.x, tower->position.y, tower->range, Fade(rangeColor, 0.05f)); // dessin du cercle avec 5% d'opacité plein Possiblement a enlever
}


bool CanTowerShoot(Tower* tower){
    if (!tower -> active) return false;
    if (tower -> type == TOWER_KING) return false;
    return tower -> lastShot >= tower ->fireRate; // si le temps mesurer depuis le dernier tire est superieur à la capacité de tirer alors a ce moment la la tour sera capable de pouvoir re-tirer 
}

// une fois que la tour a tirée on a besoin de réinitialiser le cooldown
void ResetTowerCooldown(Tower* tower) {
    tower->lastShot = 0.0f;
}
/* Explication du systeme de tirs
    lastShot += deltaTime dans l'idée deltaTime sera le temps ecoulé entre 2 frames par exemple 
        fireRate = 1.0 seconde
        deltaTime = 0.016
        cela prendrais 63 frames pour pouvoir tirer car 0.016 * 63 = 1,008
        donc pour verifier si on peut tirer il suffit de regarder si 
        lastShot >= fireRate
        puis on ire et on a besoin de réinitialiser le cooldown en re mettant
        le lastShot à 0 puis on recompte avec deltatime ainsi de suite*/



