#ifndef TOWER_H
#define TOWER_H

#include "raylib.h"
#include <stdbool.h>

// classes des differents types de tours
typedef enum { //type enum (liste d'identification)
    TOWER_KING, // = 0
    TOWER_ARCHER, // = 1
    TOWER_CANNON, // = 2
    TOWER_TYPE_COUNT // Permet de connaitre nombre total de types
} TowerType;

// Les stats d'une tour
typedef struct { // model de reference pour chaque tour
    TowerType type;
    const char* name;
    int cost;
    float damage;
    float range;
    float fireRate;
    float health;
    float maxHealth;
    Vector2 position;
} TowerStats;

// tour réelle placée sur la carte 
typedef struct { // instance réelle d'une tour 
    TowerType type;
    Vector2 position;
    int owner; // 0 = Joueurs 1 et 1 = Joueur 2
    float lastShot; //timer depuis le dernier tirs pour le cooldown
    bool active; // tours detruite ou pas
    // on copie les stats pour pouvoir les modifier plus tard
    float damage;
    float range;
    float fireRate;
    float health;
    float maxHealth;

    Texture2D texture;
} Tower;

// Les fonction getters pour la gestion des tours 
TowerStats GetTowerStats(TowerType type);
int GetTowerCost(TowerType type);

Tower CreateTower(TowerType type, Vector2 position, int owner, Texture2D texture);
void DamageTower(Tower* tower, float damage); //Inflige des degats à une tour
void UpdateTower(Tower* tower, float deltaTime);


// les fonction pour dessiner les tours 
void DrawTower(Tower* tower, Color tint);
void DrawTowerHealthBar(Tower* tower);
void DrawTowerRange(Tower* tower, Color rangeColor); // dessine le cercle de portée

// les fonction pour le combat
bool CanTowerShoot(Tower* tower); //true si la tour peut tirer
void ResetTowerCooldown(Tower* tower);// remet a 0 apres un tir

#endif

