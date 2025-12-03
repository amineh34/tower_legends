#pragma once
#include <stdbool.h>
#include <raylib.h>
#include "tower.h"
#include "player.h"

typedef enum EnemyType {
    ENEMY_ORC,
    ENEMY_ARCHER,
    ENEMY_ARROW,
    ENEMY_TYPE_COUNT
} EnemyType;

typedef enum EnemyState {
    ENEMY_IDLE,
    ENEMY_MOVING,
    ENEMY_ATTACKING,
    ENEMY_ATTACKING2,
    ENEMY_BOOSTING,
    ENEMY_DYING,
    ENEMY_DEAD
} EnemyState;

typedef enum {
    SPAWN_TOP = 0,
    SPAWN_BOTTOM = 1
} SpawnPosition;

typedef enum {
    ATTACK_LEFT = 0,
    ATTACK_RIGHT = 1
} AttackSide;

typedef struct Enemy {
    int id;
    bool alive;
    EnemyType type;
    int state;
    Vector2 position;
    Vector2 spawnPosition;
    float hp;
    float maxHp;
    int damage;
    float speed;
    float attackCooldown;
    double lastAttack;
    Vector2 target;
    Texture2D texture;
    double deathStartTime;
    int goldValue;
    void* userData;
} Enemy;


extern Texture2D enemyTextures[ENEMY_TYPE_COUNT];
extern Vector2 spawnTop;
extern Vector2 spawnBottom;
extern Vector2 attackTargetLeft; 
extern Vector2 attackTargetRight;  
extern float waveIntervalTime;              

bool InitManager();
void SpawnOne(EnemyType type);
void Enemy_Update(void);
void Enemy_Draw(void);
Enemy* Enemy_GetById(int id);
void Enemy_Damage(Enemy* e, float amount);
void Enemy_Kill(Enemy* e);
void Enemy_SetTarget(Enemy* e, Tower* target);
int Enemy_GetGoldValue(EnemyType type);
void Enemy_SetPlayer(Player* player);
Rectangle EnemyHitbox(Enemy* e);


