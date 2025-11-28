#ifndef UNIT_H
#define UNIT_H

#include "raylib.h"
#include <stdbool.h>

// classes d'identification des unités
typedef enum {
    ARCHER,
    WARRIOR,
    LANCER,
    COUNT
} UnitClass;

// role des unites 
typedef enum {
    attaquer,
    defendre
} UnitRole;



// Structure des roles des unités (blueprint)
typedef struct {
    UnitClass class;
    const char* name;
    int cost;
    float health;
    float damage;
    float attackSpeed;
    float movementSpeed; // vitesse de deplacement
    float attackRange;   // portée d'attaque
} UnitStats;

// Instance de la classe qui sera utilisee dans le jeu
typedef struct {
    UnitClass class;
    UnitRole role;
    Vector2 position;
    int owner; // quels joueur possede l'unité ?
    bool active; // si l'unité est vivante ou morte

    float health;
    float maxHealth;
    float damage;
    float attackSpeed;
    float movementSpeed;
    float attackRange;

    float lastAttack; // Comme pour les tours pouvoir timer le cooldown
    int targetIndex; // index de la cible actuelle (-1 si aucune)
    
    // Déplacement (pour les attaquants)
    Vector2 targetPos; // position de la cible de déplacement

    // Visuel
    Texture2D texture;
    Color tint;
} Unit;

// Fonctions de gestion des stats 
UnitStats GetUnitStats(UnitClass class);
int GetUnitCost(UnitClass class);

// Creation de l'unité
Unit CreateUnit(UnitClass class, UnitRole role , Vector2 position, int owner, Texture2D texture);

// Modification d'unités
void DamageUnit(Unit* unit, float damage); // infliger des dégats à une unité
void UpdateUnit(Unit* unit, float deltaTime);

// Combat
bool CanUnitAttack(Unit* unit); // vérifier si l'unité peut attaquer (cooldown)
void ResetUnitAttackCooldown(Unit* unit); 
bool IsInAttackRange(Unit* unit, Vector2 targetPos); // verifier si y'a un ennemie dans la range de l'unitée

// Déplacement (pour attaquants)
void MoveUnitTowards(Unit* unit, Vector2 targetPos, float deltaTime); // On fait deplacer l'unité vers la target
void SetUnitTarget(Unit* unit, Vector2 target);

// dessin des unités
void DrawUnit(Unit* unit);
void DrawUnitHealthBar(Unit* unit);
void DrawUnitAttackRange(Unit* unit, Color rangeColor);

#endif