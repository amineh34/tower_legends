#include "unit.h"
#include <math.h>
#include <stdlib.h>

// statistique de base pour chaque classe
static const UnitStats unitStatsBase[COUNT] = { // tableau contenant les stats de base de chaque unité
    {
        .class = ARCHER,
        .name = "Archer",
        .cost = 50,
        .health = 60.0f,
        .damage = 12.0f,
        .attackSpeed = 1.0f,
        .movementSpeed = 80.0f,
        .attackRange = 120.0f,
    },
    {
        .class = WARRIOR,
        .name = "Warrior",
        .cost = 75,
        .health = 120.0f,
        .damage = 20.0f,
        .attackSpeed = 1.5f,
        .movementSpeed = 60.0f,
        .attackRange = 30.0f,
    },
    {
        .class = LANCER,
        .name = "Lancer",
        .cost = 60,
        .health = 50.0f,
        .damage = 15.0f,
        .attackSpeed = 1.2f,
        .movementSpeed = 70.0f,
        .attackRange = 90.0f,
    }
};

// Implementation des fonctions de stats des units (fonctions getters)
UnitStats GetUnitStats(UnitClass class) { // mettre le numero de la classe 
    if (class >= 0 && class < COUNT){
        return unitStatsBase[class];
    }
    return unitStatsBase[0]; // si la classe est invalide on retourne les stats de l'archer
}

int GetUnitCost(UnitClass class) { // Fonctio
    return GetUnitStats(class).cost;
}

// Création de l'unité sur la map
Unit CreateUnit(UnitClass class, UnitRole role, Vector2 position, int owner , Texture2D texture){
    UnitStats stats = GetUnitStats(class);
    Unit unit = {0};
    unit.class = class;
    unit.role = role;
    unit.position = position;
    unit.owner = owner;
    unit.active = true;
    unit.health = stats.health;
    unit.maxHealth = stats.health;
    unit.damage = stats.damage;
    unit.attackSpeed = stats.attackSpeed;
    unit.movementSpeed = stats.movementSpeed;
    unit.attackRange = stats.attackRange;
    unit.lastAttack = 0.0f;
    unit.targetIndex = -1; // pas de cible au départ
    // Position cible (pour les attaquants)
    if (role == attaquer) {
        // Les attaquants vont vers le château ennemi
        if (owner == 0) {
            unit.targetPos = (Vector2){1180, 400};  // Château joueur 2
        } else {
            unit.targetPos = (Vector2){100, 400};   // Château joueur 1
        }
    } else {
        unit.targetPos = position;  // Les défenseurs restent sur place
    }
    unit.texture = texture;
    unit.tint = (owner == 0) ? BLUE : RED; // Couleur selon
    return unit;
}

// Infliger des degats à une unité
void DamageUnit(Unit* unit, float damage) {
    if (!unit -> active ) return; // si l'unité est déjà morte, ne rien faire
    unit -> health -= damage;
    if (unit -> health <= 0) {
        unit -> health = 0;
        unit -> active = false; // l'unité est morte
        TraceLog(LOG_INFO, "Unit killed");
    }
}

// Mettre à jour l'unité à chaque frame
void UpdateUnit(Unit* unit, float deltaTime) {
    if (!unit -> active ) return;
    // Mettre à jour le cooldown d'attaque
    unit -> lastAttack += deltaTime;
    // Déplacement pour les attaquants
    if (unit -> role == attaquer) {
        MoveUnitTowards(unit, unit -> targetPos, deltaTime);
    }
}

// Vérifier si une unité peut attaquer
bool CanUnitAttack(Unit* unit) {
    if (!unit -> active) return false;
    return unit -> lastAttack >= ( unit -> attackSpeed); // meme fonctionnement que le cooldown de la tower voir explication dans tower.c à la fin 
}

// Réinitialiser le cooldown d'attaque
void ResetUnitAttackCooldown(Unit* unit) {
    unit -> lastAttack = 0.0f; // l'unit devra 
}

// Vérifier si une cible est à portée d'attaque
bool IsInAttackRange(Unit* unit, Vector2 targetPos) {
    if (!unit -> active) return false;

    //Calcule de la distance manuellement
    float dx = targetPos.x - unit -> position.x;
    float dy = targetPos.y - unit -> position.y;
    float distance = sqrtf(dx * dx + dy * dy);
    return distance <= unit -> attackRange;
}

// définir une nouvelle cible pour une unité
void SetUnitTarget(Unit* unit, Vector2 target) { // changer la destination de l'unité
    unit -> targetPos = target; // rediriger l'unité vers la nouvelle position
}

void MoveUnitTowards(Unit* unit, Vector2 target, float deltaTime) {
    if (!unit -> active) return;
    Vector2 direction = { // calculer le vecteur de direction pour aller vers la cible
        target.x - unit -> position.x,
        target.y - unit -> position.y 
    };
    // Calculer la distance du vecteur calculer precedament 
    float distance = sqrtf(direction.x * direction.x + direction.y * direction.y);
    if (distance < 5.0f) return; // si proche de la cible, ne pas bouger, permet de eviter que l'unité fait des va et vient
    direction.x /= distance; // normaliser le vecteur
    direction.y /= distance;
    /*Normaliser le vecteur vas nous permettre de déplacer l'unité à une vitesse constante, indépendamment de la distance à la cible*/
    float moveDistance = unit -> movementSpeed * deltaTime; // distance à parcourir cette frame
    if (moveDistance > distance) {
        moveDistance = distance; // ne pas dépasser la cible
    }
    // deplacer l'unité
    unit -> position.x += direction.x * moveDistance;
    unit -> position.y += direction.y * moveDistance;
}

// Dessiner une unité
void DrawUnit(Unit* unit) {
    if (!unit -> active) return;
    // dessiner la texture que des unités vivants
    if (unit -> texture.id > 0) {
        Vector2 drawPos = {
            unit -> position.x - unit -> texture.width / 2,
            unit -> position.y - unit -> texture.height / 2
        };
        DrawTextureV(unit -> texture, drawPos, unit -> tint);
    } else {
        // Dessiner un cercle si pas de texture
        float radius = 15;
        DrawCircleV(unit -> position, radius, unit -> tint);
        DrawCircleLines(unit -> position.x, unit -> position.y, radius, BLACK);
    }
    if (unit -> role == defendre) {
        // petit cercle dorée au dessus pour dire que c'est un defenseur
        DrawCircle(unit -> position.x, unit -> position.y - 20, 5, GOLD);
    }
}

// Dessiner la barre de vie de l'unité
void DrawUnitHealthBar(Unit* unit) {
    if (!unit -> active) return;
    float healthPercent = unit->health / unit->maxHealth;
    float barWidth = 40;
    float barHeight = 6;
    float barX = unit->position.x - barWidth / 2;
    float barY = unit->position.y - 30;
    // Fond
    DrawRectangle(barX, barY, barWidth, barHeight, DARKGRAY);
    // Barre de vie colorée
    Color healthColor = GREEN;
    if (healthPercent < 0.3f) healthColor = RED;
    else if (healthPercent < 0.6f) healthColor = ORANGE;
    
    DrawRectangle(barX, barY, barWidth * healthPercent, barHeight, healthColor);
    // Contour
    DrawRectangleLines(barX, barY, barWidth, barHeight, BLACK);
}



