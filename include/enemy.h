#pragma once
#include <stdbool.h>
#include <raylib.h>
#include "tower.h"
#include "player.h"

#define ENEMY_DEFAULT_MAX 256

typedef enum EnemyType {
    ENEMY_FOOTMAN = 0,
    ENEMY_ARCHER,
    ENEMY_CAVALRY,
    ENEMY_TYPE_COUNT
} EnemyType;

typedef enum EnemyState {
    ENEMY_IDLE = 0,
    ENEMY_MOVING,
    ENEMY_ATTACKING,
    ENEMY_DYING,
    ENEMY_DEAD
} EnemyState;

typedef enum EnemySide {
    ENEMY_SIDE_LEFT = 0,
    ENEMY_SIDE_RIGHT
} EnemySide;

typedef struct Enemy {
    int id;
    EnemyType type;
    EnemyState state;
    EnemySide side;

    Vector2 position;
    Vector2 velocity;
    Vector2 spawnPosition;

    float hp;
    float maxHp;
    float damage;
    float attackRange;
    float attackCooldown; // seconds
    float lastAttack; // seconds since last attack

    float speed; // units/sec

    Tower* target; // pointer to the target tower (NULL if none)

    bool active;
    Texture2D texture;
    int spriteFrame;

    void* userData; // extension point
} Enemy;

/* Gestion globale et configuration (beaucoup de variables globales) */
extern const char* g_enemySpritePaths[ENEMY_TYPE_COUNT];
extern Texture2D g_enemyTextures[ENEMY_TYPE_COUNT];

extern Vector2 g_spawnTop;           // position de spawn en haut (milieu)
extern Vector2 g_spawnBottom;        // position de spawn en bas (milieu)
extern Vector2 g_attackTargetLeft;   // position cible gauche (par défaut)
extern Vector2 g_attackTargetRight;  // position cible droite (par défaut)

/* Wave & spawn globals */
extern int g_enemyMaxCount;               // nombre max total
extern int g_enemyActiveLimit;            // nombre max d'ennemis actifs
extern int g_enemiesPerWave;              // nombres d'ennemis par vague
extern float g_waveInterval;              // temps entre vagues
extern float g_spawnIntervalBetween;      // temps entre spawn d'ennemis d'une même vague
extern bool  g_spawnTopEnabled;           // spawn top/bottom activable

/* Manager */
bool Enemy_InitManager(int capacity, Player* players, int playerCount);
void Enemy_DestroyManager(void);
void Enemy_LoadResources(void);
void Enemy_UnloadResources(void);
void Enemy_ResetManager(void);

/* Waves / Spawns */
void Enemy_SpawnWave(bool fromTop);
void Enemy_SpawnOne(EnemyType type, Vector2 pos, EnemySide side);

/* Update / Draw */
void Enemy_Update(float dt);
void Enemy_Draw(void);

/* Helpers / Access */
int  Enemy_GetActiveCount(void);
Enemy* Enemy_GetById(int id);
void Enemy_Damage(Enemy* e, float amount);
void Enemy_Kill(Enemy* e);
void Enemy_SetTarget(Enemy* e, Tower* target);

/* Behaviour hooks (simple default behaviors) */
void Enemy_Behavior_MoveToTarget(Enemy* e, float dt);
void Enemy_Behavior_Attack(Enemy* e, float dt);
