#include "enemy.h"
#include "game.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#include <raylib.h>
#include <float.h>
#include <stdio.h>

//Valeurs en or pour chaque type d'ennemi 
static const int enemyGoldValues[ENEMY_TYPE_COUNT] = {
    25, //ENEMY_ORC
    35, //ENEMY_ARCHER
    10  //ENEMY_ARROW
};

//Pointeur vers le joueur qui recevra l'or
static Player* rewardPlayer = NULL;

//Défini quel joueur reçoit l'or
void Enemy_SetPlayer(Player* player){
    rewardPlayer = player;
}

//obtenir la valeur en or selon le type d'ennemi tue
int Enemy_GetGoldValues(EnemyType type){
    if(type >= 0 && type < ENEMY_TYPE_COUNT){
        return enemyGoldValues[type];
    }
    return 0;
}

Texture2D enemyTextures[ENEMY_TYPE_COUNT];
const char* enemySpritePaths[ENEMY_TYPE_COUNT] = {
    "assets/V1/ennemies/Orc.png",
    "assets/V1/ennemies/Soldier.png",
    "assets/V1/ennemies/arrow.png"
};
Rectangle obstacles[] = {};
int obstacleCount = 2;


Vector2 spawnTop     = { 550, 20 };
Vector2 spawnBottom  = { 550, 640 };
Vector2 attackTargetLeft  = { 1000, 320 };
Vector2 attackTargetRight = { 30, 320 };
static const int frames_orc[]     = { 6,8,6,6,4,4 }; 
static const int frames_soldier[] = { 6,8,6,6,9,4,4 };
static const int frames_arrow[]   = { 1 };
static const int* enemyTypeFrames[] = {
    frames_orc,
    frames_soldier,
    frames_arrow 
};
static const int enemyTypeStateCounts[] = {
    6,
    7,
    1  
};



static const int enemyCanSpawn[ENEMY_TYPE_COUNT] = { 1, 1, 0 }; 
static const int enemySpawnPref[ENEMY_TYPE_COUNT] = { SPAWN_TOP, SPAWN_BOTTOM, SPAWN_TOP };
static const int enemyAttackPref[ENEMY_TYPE_COUNT] = { ATTACK_LEFT, ATTACK_RIGHT, ATTACK_RIGHT };
float timer = 0.0f;
float waveInterval = 12.0f;
static int enemyCapacity = 20;
static int nextEnemyId = 1;
static float spawnIntervalBetween = 1.0f; // 1 second between spawns
static float spawnTimer = 0.0f;
static int enemiesPerWave = 30;
static int spawnedThisWave = 0;
static int waveIndex = 1;
Enemy *enemies;
static int waveSpawning = true;
static int enemy_vivant = 0;

static int FindFreeSlot(void); // délcaration des fonctions ici pour eviter une erreur d'utilisation de fonction non declarer puis implementer à la fin du code
static void Enemy_Move(float dt); // délcaration des fonctions ici pour eviter une erreur d'utilisation de fonction non declarer puis implementer à la fin du code

static void InitEnemy(Enemy* e, EnemyType t, Vector2 pos) {
    e->id = nextEnemyId++;
    e->alive = true;
    e->type = t;
    e->state = ENEMY_MOVING;
    e->position = pos;
    e->spawnPosition = pos;
    e->hp = 100.0f;
    e->maxHp = 100.0f;
    e->damage = 0; // j'ai retiré les degats pendant que je mettais en place le systeme de carte
    e->speed = 1;
    e->attackCooldown = 1;
    e->lastAttack = 0;
    e->target = (enemyAttackPref[t] == ATTACK_LEFT) ? attackTargetLeft : attackTargetRight;
    e->texture = enemyTextures[t];
    e->goldValue = enemyGoldValues[t];
    e->userData = NULL;
    e->deathStartTime = 0;
}
bool InitManager() {
    if(enemyTextures[0].id == 0){
        for (int i = 0; i < ENEMY_TYPE_COUNT; i++) {
            enemyTextures[i] = LoadTexture(enemySpritePaths[i]);
        }
        enemies = (Enemy*)calloc(enemyCapacity,sizeof(Enemy));
    }
    if (!enemies) return false;
    Enemy_Update();
    return true;
}

void SpawnOne(EnemyType type) {
    if (!enemies) return;
    if (!enemyCanSpawn[type]) return; // Arrow: not spawnable
    if (spawnedThisWave >= enemyCapacity) return;
    int slot = FindFreeSlot();
    if (slot < 0) return;
    Enemy* e = &enemies[slot];
    memset(e, 0, sizeof(Enemy));
    // set spawn position according to type preference:
    Vector2 spawnPos = (enemySpawnPref[type] == SPAWN_BOTTOM) ? spawnBottom : spawnTop;
    InitEnemy(e, type, spawnPos);
    // set attack target according to type preference:
    e->target = (enemyAttackPref[type] == ATTACK_LEFT) ? attackTargetLeft : attackTargetRight;
    // Assign a real tower target pointer (prefer king tower on the nearest side)
    if (e->target.x > 640) {
        // Right side -> player2
        Player* p = GetPlayer2();
        if (p) {
            Tower* t = GetKingTower(p);
            if (t) {
                e->userData = t;
                e->target = t->position;
            }
        }
    } else {
        // Left side -> player1
        Player* p = GetPlayer1();
        if (p) {
            Tower* t = GetKingTower(p);
            if (t) {
                e->userData = t;
                e->target = t->position;
            }
        }
    }
    enemy_vivant++;
}

void Enemy_Damage(Enemy* e, float amount) {
    if (!e || !e->alive) return;
    e->hp -= amount;
    if (e->hp <= 0.0f) {
        e->hp = 0.0f;
        Enemy_Kill(e);
    }
}

void Enemy_Kill(Enemy* e) {
    if (!e || !e->alive) return;

    //Donner l'or au joeur quand un ennemi meurt
    if(rewardPlayer != NULL && rewardPlayer->isAlive){
        AddGold(rewardPlayer, e->goldValue);
        TraceLog(LOG_INFO,"Ennemi tué! +%d gold pour joueur %d (Type: %d)",
        e->goldValue, rewardPlayer->id + 1, e->type);
    }

    e->state = ENEMY_DYING;
    enemy_vivant--;
    if (e->deathStartTime == 0) {
        e->deathStartTime = GetTime();
    }
}

void SelectTarget(Enemy* e) {
    e->target = (Vector2){550,250};
}


void Enemy_Update() {
    if (!enemies) return;
    float dt = GetFrameTime();

    Enemy_Move(dt);

    timer += dt * 5.0f; 

    if (enemy_vivant == 0 && spawnedThisWave > 0) {
        waveIndex++;
        waveSpawning = true;
        spawnedThisWave = 0;
    }

    spawnTimer += dt;
    if (waveSpawning && spawnTimer >= spawnIntervalBetween) {
        spawnTimer = 0.0f;
        EnemyType t = (EnemyType)(spawnedThisWave % ENEMY_TYPE_COUNT);
        SpawnOne(t);
        spawnedThisWave++;
        if (spawnedThisWave >= enemiesPerWave || spawnedThisWave >= enemyCapacity) {
            spawnedThisWave = 0;
            waveSpawning = false;
        }
    }

    for (int i = 0; i < enemyCapacity; ++i) {
        Enemy* e = &enemies[i];
        if ((e->state == ENEMY_DYING && e->type== 0) || e->state == ENEMY_DEAD) {
            // ensure death start time is set when death begins
            if (e->deathStartTime == 0) e->deathStartTime = GetTime();
            double elapsed = GetTime() - e->deathStartTime;
            int type = e->type;
            int stateIndex = ENEMY_DYING;
            if (stateIndex >= enemyTypeStateCounts[type]) {
                stateIndex = enemyTypeStateCounts[type] - 1;
            }
            float perFrame = 0.12f; 
            int frames = enemyTypeFrames[type][stateIndex];
            float deathDuration = frames * perFrame;
            if (elapsed >= deathDuration) {
                e->alive = false;
                e->state = 0;
                e->deathStartTime = 0.0;
            }
        }
        if (e->state == ENEMY_ATTACKING) {
        if (e->deathStartTime == 0) e->deathStartTime = GetTime(); // timer d'attaque
        double elapsed = GetTime() - e->deathStartTime;

        int type = e->type;
        int stateIndex = ENEMY_ATTACKING;
        if (stateIndex >= enemyTypeStateCounts[type]) {
            stateIndex = enemyTypeStateCounts[type] - 1;
        }
        float perFrame = 0.12f;
        int frames = enemyTypeFrames[type][stateIndex];
        float attackDuration = frames * perFrame;

        if (elapsed >= attackDuration) {
            // Apply damage to target tower if set
            if (e->userData) {
                Tower* targetTower = (Tower*)e->userData;
                // Only damage if still active
                if (targetTower->active) {
                    DamageTower(targetTower, (float)e->damage);
                }
            }
            // Fin animation attaque → retour idle
            e->state = ENEMY_IDLE;
            e->deathStartTime = 0.0;
            e->lastAttack = GetTime();
        }
    }

    if (e->state == ENEMY_IDLE) {
        double now = GetTime();
        if (now - e->lastAttack >= e->attackCooldown) {
            e->state = ENEMY_ATTACKING;
            e->deathStartTime = 0.0; // reset timer
            }
        }
    }
}

void Enemy_Draw(void) {
    if (!enemies)return;
    timer += GetFrameTime()*5.0f;
    for (int i = 0; i < enemyCapacity; ++i) {
        Enemy* e = &enemies[i];
        if (e->alive || e->state == ENEMY_DYING || e->state == ENEMY_DEAD) {
            int type = e->type;
            int stateIndex = e->state;
            if (stateIndex < 0) stateIndex = 0;
            if (stateIndex >= enemyTypeStateCounts[type]) {
                stateIndex = enemyTypeStateCounts[type] - 1;
            }
            int frames = enemyTypeFrames[type][stateIndex];
            int frameIndex = 0;
            if ((e->state == ENEMY_DYING && type== 0) || e->state == ENEMY_DEAD) {
                // use per-enemy death timer so the death animation runs once from frame 0
                if (e->deathStartTime == 0) e->deathStartTime = GetTime();
                float perFrame = 0.12f;
                double elapsed = GetTime() - e->deathStartTime;
                int idx = (int)(elapsed / perFrame);
                if (idx >= frames) idx = frames - 1;
                frameIndex = idx;
            } 
            if (e->state == ENEMY_ATTACKING) {
                if (e->deathStartTime == 0) e->deathStartTime = GetTime();
                float perFrame = 0.12f;
                double elapsed = GetTime() - e->deathStartTime;
                int idx = (int)(elapsed / perFrame);
                if (idx >= frames) idx = frames - 1;
                frameIndex = idx;
            }else {
                frameIndex = ((int)timer) % frames;
            }
            Rectangle source = (Rectangle){ frameIndex * 100, e->state * 100, 100, 100 };
            Rectangle dest = (Rectangle){ e->position.x, e->position.y, 100*2, 100*2 };
            if (e->target.x < e->position.x) source.width = -source.width;
            DrawTexturePro(e->texture, source, dest, (Vector2){0,0}, 0, WHITE);
        }
    }
}

Enemy* Enemy_GetById(int id) {
    if (id <= 0 || !enemies) return NULL;
    for (int i = 0; i < enemyCapacity; ++i) {
        if (enemies[i].alive && enemies[i].id == id) return &enemies[i];
    }
    return NULL;
}

int FindFreeSlot() {
    for (int i = 0; i < enemyCapacity; ++i) {
        if (!enemies[i].alive) return i;
    }
    return -1;
}

void Exit_ennemies(){
    if(enemyTextures==NULL){
        for (int i = 0; i < ENEMY_TYPE_COUNT; i++) {
            UnloadTexture(enemyTextures[i]);
        }
    }
}   
void Enemy_Move(float dt) {
    if (!enemies) return;

    for (int i = 0; i < enemyCapacity; i++) {
        Enemy* e = &enemies[i];
        if (!e->alive) continue;
        if (e->state != ENEMY_MOVING) continue;
        Vector2 dir = { e->target.x - e->position.x, e->target.y - e->position.y };
        float distance = sqrtf(dir.x*dir.x + dir.y*dir.y);

        if (distance > 0.0f) {
            dir.x /= distance;
            dir.y /= distance;
            Vector2 newPos = {e->position.x + dir.x * e->speed, e->position.y + dir.y * e->speed };
            Rectangle newRect = { newPos.x, newPos.y, 20, 20 };

            bool blocked = false;

            for (int k = 0; k < obstacleCount; k++) {
                if (CheckCollisionRecs(newRect, obstacles[k])) {
                    blocked = true;
                    break;
                }
            }

            for (int j = 0; j < enemyCapacity; j++) {
                if (i == j) continue;
                Enemy* other = &enemies[j];
                if (!other->alive) continue;
                if (CheckCollisionRecs(newRect, EnemyHitbox(other))) {
                    blocked = true;
                    break;
                }
            }

            if (!blocked) {
                e->position = newPos;
                if (distance <= e->speed) {
                    if (e->type == ENEMY_ORC || e->type == ENEMY_ARCHER) {
                        e->state = ENEMY_ATTACKING;
                    }
                }
            } else {
                Vector2 sideStep = { -dir.y, dir.x };
                Vector2 altPos = { e->position.x + sideStep.x * e->speed, e->position.y + sideStep.y * e->speed };
                Rectangle altRect = { altPos.x, altPos.y, 20, 20 };

                bool altBlocked = false;
                for (int k = 0; k < obstacleCount; k++) {
                    if (CheckCollisionRecs(altRect, obstacles[k])) {
                        altBlocked = true;
                        break;
                    }
                }
                for (int j = 0; j < enemyCapacity; j++) {
                    if (i == j) continue;
                    Enemy* other = &enemies[j];
                    if (!other->alive) continue;
                    if (CheckCollisionRecs(altRect, EnemyHitbox(other))) {
                        altBlocked = true;
                        break;
                    }
                }

                if (!altBlocked) {
                    e->position = altPos; 
                } else {
                    SelectTarget(e);
                }
            }
        }
    }
}


Rectangle EnemyHitbox(Enemy* e) {
    return (Rectangle){ e->position.x, e->position.y, 20, 20 };
}


