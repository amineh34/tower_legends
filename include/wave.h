#pragma once
#include <raylib.h>
#include "tower.h"
#include "player.h"
#include "card_system.h"

typedef enum EnemyType {
    ENEMY_ORC,
    ENEMY_SLIME,
    ENEMY_GHOST,
    ALLY_BLUE_ARCHER,
    ALLY_RED_ARCHER,
    ALLY_BLUE_LANCER,
    ALLY_RED_LANCER,
    ALLY_BLUE_SOLDIER,
    ALLY_RED_SOLDIER,
    ALLY_PENGU,
    ENEMY_TYPE_COUNT
} EnemyType;

typedef enum EnemyState {
    ENEMY_ATTACK01,
    ENEMY_ATTACK02,
    ENEMY_DYING,
    ENEMY_HURT,
    ENEMY_IDLE,
    ENEMY_WALKING,
    ENEMY_STATE_COUNT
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
    float damage;
    float speed;
    Texture2D texture;
    int enemy_id;
    Tower *cible;
    int player;
    double deathStartTime;
    float timer;
} Enemy;


extern Vector2 spawnTop;
extern Vector2 spawnBottom;
extern float waveIntervalTime;

void InitWave();
void SpawnOne(EnemyType type);
int SpawnOneUnit(CardType type_card,int couleur , Vector2 pos);
void Wave_Update(void);
void UnloadEnemyTextures(void);
void Enemy_Draw(void);
Enemy *Enemy_GetById(int id);
void Enemy_Damage(Enemy* e, float amount);
void Enemy_Kill(Enemy* e);
void DespawnUnit(Enemy *e);
void Enemy_SetTarget(Enemy* e, Tower* target);
void Enemy_SetPlayer(Player* player);
Rectangle EnemyHitbox(Enemy* e);
void UnloadEnemyTextures(void);
void Enemy_Update(Enemy *e);
void Enemy_Move(Enemy *e);
void Enemyattack(Enemy *e);  
void EnemyDie(Enemy *e);
void ResetWave();
int GetWaveIndex(void);
void IncreaseUnitHp(int playerid,int type, int amount);



