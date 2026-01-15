#include "wave.h"
#include "game.h"
#include "card_system.h"
#include "tower.h"
#include "player.h"
#include "arrow.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <raylib.h>
#include <float.h>
#include <stdio.h>

// Définition du nombre d'images pour chaque animation (spritesheet)
const int enemyTypeFramesPerState[ENEMY_TYPE_COUNT][ENEMY_STATE_COUNT]= {
    { 6,6,4,4,6,8 }, // Orc
    { 8,8,10,4,6,8},  // Slime
    { 2,2,4,1,2,2}, // Ghost
    { 8,8,8,8,1,4},
    { 8,8,8,8,1,4},
    { 4,4,4,4,4,6},
    { 4,4,4,4,4,6},
    { 3,3,3,3,3,6},
    { 3,3,3,3,3,6},
    {11,14,1,4,5,8}
};

// Taille en pixel d'une case de l'animation
const int enemyTypeTextureSquareDimentions[ENEMY_TYPE_COUNT] ={
    100, // Orc
    96, // Slime
    256, //ghost
    192,
    192,
    192,
    192,
    320,
    320,
    128
};


Texture2D enemyTextures[ENEMY_TYPE_COUNT][ENEMY_STATE_COUNT];
static const char *enemyTexturePaths[ENEMY_TYPE_COUNT][ENEMY_STATE_COUNT] = {
    // ... Chemins des textures omis pour la lisibilité, ils sont là dans ton code d'origine
    // (J'ai bien gardé tout le bloc de chemins de ton fichier original)
    {
        "assets/V1/ennemies/Orc/Orc-Attack01.png",
        "assets/V1/ennemies/Orc/Orc-Attack02.png",
        "assets/V1/ennemies/Orc/Orc-Death.png",
        "assets/V1/ennemies/Orc/Orc-Hurt.png",
        "assets/V1/ennemies/Orc/Orc-Idle.png",
        "assets/V1/ennemies/Orc/Orc-Walk.png"
    },
    {
        "assets/V1/ennemies/Slime/Monster_Slime_Attack1-Sheet.png",
        "assets/V1/ennemies/Slime/Monster_Slime_Attack2-Sheet.png",
        "assets/V1/ennemies/Slime/Monster_Slime_Death-Sheet.png",
        "assets/V1/ennemies/Slime/Monster_Slime_Hurt-Sheet.png",
        "assets/V1/ennemies/Slime/Monster_Slime_Idle-Sheet.png",
        "assets/V1/ennemies/Slime/Monster_Slime_Walk-Sheet.png"
    },
    {
        "assets/V1/ennemies/Ghost/ghost_attack.png",
        "assets/V1/ennemies/Ghost/ghost_attack.png",
        "assets/V1/ennemies/Ghost/ghost_dying.png",
        "assets/V1/ennemies/Ghost/ghost_hurt.png",
        "assets/V1/ennemies/Ghost/ghost_idle.png",
        "assets/V1/ennemies/Ghost/ghost_moving.png"
    },
    {
        "assets/V1/unite/blue/archer/Archer_Shoot.png",
        "assets/V1/unite/blue/archer/Archer_Shoot.png",
        "assets/V1/unite/blue/archer/Archer_Shoot.png",
        "assets/V1/unite/blue/archer/Archer_Shoot.png",
        "assets/V1/unite/blue/archer/Archer_Run.png",
        "assets/V1/unite/blue/archer/Archer_Run.png"
    },
    {
        "assets/V1/unite/red/archer/Archer_Shoot.png",
        "assets/V1/unite/red/archer/Archer_Shoot.png",
        "assets/V1/unite/red/archer/Archer_Shoot.png",
        "assets/V1/unite/red/archer/Archer_Shoot.png",
        "assets/V1/unite/red/archer/Archer_Run.png",
        "assets/V1/unite/red/archer/Archer_Run.png"
    },
    {
        "assets/V1/unite/blue/soldat/Warrior_Attack1.png",
        "assets/V1/unite/blue/soldat/Warrior_Attack1.png",
        "assets/V1/unite/blue/soldat/Warrior_Attack1.png",
        "assets/V1/unite/blue/soldat/Warrior_Attack1.png",
        "assets/V1/unite/blue/soldat/Warrior_Attack1.png",
        "assets/V1/unite/blue/soldat/Warrior_Run.png"
    },
{
        "assets/V1/unite/red/soldat/Warrior_Attack1.png",
        "assets/V1/unite/red/soldat/Warrior_Attack1.png",
        "assets/V1/unite/red/soldat/Warrior_Attack1.png",
        "assets/V1/unite/red/soldat/Warrior_Attack1.png",
        "assets/V1/unite/red/soldat/Warrior_Attack1.png",
        "assets/V1/unite/red/soldat/Warrior_Run.png"
    },
    {
        "assets/V1/unite/blue/lancer/Lancer_Right_Attack.png",
        "assets/V1/unite/blue/lancer/Lancer_Right_Attack.png",
        "assets/V1/unite/blue/lancer/Lancer_Right_Attack.png",
        "assets/V1/unite/blue/lancer/Lancer_Right_Attack.png",
        "assets/V1/unite/blue/lancer/Lancer_Right_Attack.png",
        "assets/V1/unite/blue/lancer/Lancer_Run.png"
    },
    {
        "assets/V1/unite/red/lancer/Lancer_Right_Attack.png",
        "assets/V1/unite/red/lancer/Lancer_Right_Attack.png",
        "assets/V1/unite/red/lancer/Lancer_Right_Attack.png",
        "assets/V1/unite/red/lancer/Lancer_Right_Attack.png",
        "assets/V1/unite/red/lancer/Lancer_Right_Attack.png",
        "assets/V1/unite/red/lancer/Lancer_Run.png"
    },
    {
        "assets/V1/unite/Pengu/pengu_attack_peck.png",
        "assets/V1/unite/Pengu/pengu_attack_ray.png",
        "assets/V1/unite/Pengu/pengu_fx_freeze.png",
        "assets/V1/unite/Pengu/pengu_hurt.png",
        "assets/V1/unite/Pengu/pengu_idle.png",
        "assets/V1/unite/Pengu/pengu_move.png"
    }
};

static int player_unit_hp[2][2] = {
    {350,350},
    {200,200}
};


Rectangle obstacles[] = {};
int obstacleCount = 0;

// Points d'apparition des monstres
Vector2 spawnPoints[2] = {
    { 550, 20 },
    { 550, 640 }
};


static int waveIndex = 0;
static int waveSpawning = false;

static int enemyCapacity = 2000;
static int enemiesPerWave = 5;
static int spawnedThisWave = 0;
static int enemy_vivant = 0;

static int nextEnemyId = 1;

float waveInterval = 6.0f;
float wavetimer = 15.0f;
static float spawnIntervalBetween = 0.5f;
static float spawnTimer = 0.0f;

Enemy *enemies;


void LoadEnemyTextures(){
    for (int t = 0; t < ENEMY_TYPE_COUNT; t++)
    {
        for (int s = 0; s < ENEMY_STATE_COUNT; s++)
        {
            enemyTextures[t][s] = LoadTexture(enemyTexturePaths[t][s]);
        }
    }
}

void UnloadEnemyTextures(){
    for (int t = 0; t < ENEMY_TYPE_COUNT; t++)
    {
        for (int s = 0; s < ENEMY_STATE_COUNT; s++)
        {
            UnloadTexture(enemyTextures[t][s]);
        }
    }
}


// L'IA pour choisir qui attaquer
int SelectTargetEnemy(Enemy* e) {

    bool jeSuisBleu = (e->type == ALLY_BLUE_ARCHER || e->type == ALLY_BLUE_LANCER || e->type == ALLY_BLUE_SOLDIER);
    bool jeSuisRouge = (e->type == ALLY_RED_ARCHER || e->type == ALLY_RED_SOLDIER || e->type == ALLY_RED_LANCER);
    int start = e->id % enemyCapacity;

    for (int i = 0; i < enemyCapacity; i++) {
        int index = (start + i) % enemyCapacity;
        Enemy* other = &enemies[index];
        if (other == e || !other->alive || other->state == ENEMY_DYING) continue;

        // des verifications pour savoir qui est ami et qui est ennemi
        bool autreEstBleu = (other->type == ALLY_BLUE_ARCHER || other->type == ALLY_BLUE_LANCER || other->type == ALLY_BLUE_SOLDIER);
        bool autreEstRouge = (other->type == ALLY_RED_ARCHER || other->type == ALLY_RED_SOLDIER || other->type == ALLY_RED_LANCER);



        // Les bleus n'attaquent pas les bleus
        if (jeSuisBleu && autreEstBleu) continue;

        // Les rouges n'attaquent pas les rouges
        if (jeSuisRouge && autreEstRouge) continue;

        // Si je suis un monstre (Orc, etc), je n'attaque pas ceux de ma race exacte
        if (!jeSuisBleu && !jeSuisRouge && other->type == e->type) continue;


        // Calcul distance : si on est assez près, on attaque
        Vector2 diff = { e->position.x - other->position.x, e->position.y - other->position.y };
        float centerDistSq = diff.x * diff.x + diff.y * diff.y;

        if (centerDistSq < 160000) {
            e->enemy_id = other->id;
            return 1;
        }
    }

    return 0;
}

void AttackArcher(Enemy *e) {
    if (SelectTargetEnemy(e)) {
        e->state = ENEMY_ATTACK01;
        e->texture = enemyTextures[e->type][e->state];
        // On tire une flèche au bon moment de l'animation
        if (3 == ((int)e->timer) % enemyTypeFramesPerState[e->type][e->state]) {
            ShootArrow(e,Enemy_GetById(e->enemy_id)); // Appelle arrow.c
            e->timer ++;
        }
    }else {
        e->state = ENEMY_WALKING;
        e->texture = enemyTextures[e->type][e->state];
        Enemy_Move(e);
    }
}


// Trouver une tour adverse à cibler
void SelectTargetTower(Enemy* e) {
    if (!e || !e->alive) return;

    bool jeSuisBleu = (e->type == ALLY_BLUE_ARCHER || e->type == ALLY_BLUE_LANCER || e->type == ALLY_BLUE_SOLDIER);
    bool jeSuisRouge = (e->type == ALLY_RED_ARCHER || e->type == ALLY_RED_SOLDIER || e->type == ALLY_RED_LANCER);


    Player* ciblePlayer = NULL;

    // Définir le joueur adverse
    if (jeSuisBleu) {
        ciblePlayer = GetPlayer2();
    } else if (jeSuisRouge) {
        ciblePlayer = GetPlayer1();
    } else {
        ciblePlayer = e->player ? GetPlayer1() : GetPlayer2();
    }

    e->cible = NULL;

    // On cherche la tour la plus proche
    for (int i = 0; i < MAX_TOWERS; i++) {
        Tower *tower = GetPlayerTower(ciblePlayer, i);
        float dist = 100000;
        float distnew;
        if (tower != NULL && tower->active) {
            distnew = sqrt(tower->position.x * tower->position.x + tower->position.y * tower->position.y);
            if (distnew<dist) {

                dist = distnew;
                e->cible = tower;
            }

        }
    }
}


int FindFreeSlot() {
    for (int i = 0; i < enemyCapacity; ++i) {
        if (!enemies[i].alive) return i;
    }
    return -1;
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
    e->state = ENEMY_DYING;
    e->texture = enemyTextures[e->type][ENEMY_DYING];
}

static void InitEnemy(Enemy* e, EnemyType t, Vector2 pos) {
    e->id = nextEnemyId++;
    e->alive = true;
    e->type = t;
    e->state = ENEMY_WALKING;
    e->position = pos;
    e->spawnPosition = pos;
    // réglage health selon le type
    if (t == ENEMY_SLIME) {
        e->maxHp = 170.0f+ 5.0 * waveIndex;
    }
    else if (t == ENEMY_GHOST) {
        e->maxHp = 270.0f + 5.0 * waveIndex;
    }
    else if (t == ENEMY_ORC) {
        e->maxHp = 200.0f + 5.0 * waveIndex;
    }
    else {
        e->maxHp = 100.0f; // Pour tous les autres
    }
    e->hp = e->maxHp;
    e->damage = 10;
    e->speed = 1;
    e->texture = enemyTextures[t][ENEMY_WALKING];
    e->cible = NULL;
    e->player = GetRandomValue(0, 1);
    e->deathStartTime = 0;
    e->timer = 0.0f;
}

// Initialise le tableau d'ennemis
void InitWave() {
    if(waveIndex == 0){
        enemies = (Enemy*)calloc(enemyCapacity,sizeof(Enemy));
        LoadEnemyTextures();
        waveIndex = 1;
    }

    if(!enemies) return;
    return;
}

// Fait apparaître un monstre (Vague)
void SpawnOne(EnemyType type) {
    if (!enemies) return;
    if (spawnedThisWave >= enemyCapacity) return;

    int slot = FindFreeSlot();
    if (slot < 0) return;

    Enemy* e = &enemies[slot];
    memset(e, 0, sizeof(Enemy));


    // Logique de position aléatoire en haut ou en bas
    float centreX = (float)GetScreenWidth() / 2.0f;
    float distanceDuBord = 100.0f;
    Vector2 spawnPos;
    if (GetRandomValue(0, 1) == 0) {
        spawnPos = (Vector2){ centreX, distanceDuBord };
    } else {
        spawnPos = (Vector2){ centreX, (float)GetScreenHeight() - distanceDuBord };
    }



    InitEnemy(e, type, spawnPos);
    enemy_vivant++;
}

// Fait apparaître une unité achetée par le joueur
int SpawnOneUnit(CardType type_card,int couleur , Vector2 pos) {
    if (!enemies) return 0;
    if (spawnedThisWave >= enemyCapacity) return 0;

    int slot = FindFreeSlot();
    if (slot < 0) return 0;

    Enemy* e = &enemies[slot];
    memset(e, 0, sizeof(Enemy));
    EnemyType type = 3 + 2*type_card + couleur; // Calcul savant pour trouver le bon ID de texture
    InitEnemy(e, type, pos);
    e->maxHp += player_unit_hp[type_card-1][couleur];
    e->hp = e->maxHp;
    return e->id;
}

int GetWaveIndex(void) {
    return waveIndex;
}

// Mise à jour globale des vagues (Timer, Spawn automatique)
void Wave_Update() {

    if (!enemies) return;
    float dt = GetFrameTime();
    if (enemy_vivant <= 0 && !waveSpawning) {
        wavetimer += dt; // On incrémente le timer d'attente

        if (wavetimer > waveInterval) {
            printf("Wave %d completed!\n", waveIndex);

            waveIndex++;            // Nouvelle vague
            enemiesPerWave += 2;    // Plus d'ennemis (difficulté croissante)
            waveSpawning = true;    // On active le spawn
            spawnedThisWave = 0;    // On reset le compteur d'apparition
            enemy_vivant = 0;
            wavetimer = 0.0f;       // On remet le timer à 0 pour la prochaine fois
        }
    }
        spawnTimer += dt;



    if (waveSpawning && spawnTimer >= spawnIntervalBetween) {
        spawnTimer =0.0f;
        if (spawnedThisWave < enemiesPerWave && spawnedThisWave < enemyCapacity) {
            EnemyType t;
            // Choix du type de monstre selon la vague
            if (waveIndex<5 ) {
                t = 1;
            }else if (waveIndex>=5 && waveIndex<10) {
                t = 0;
            }else {
                t= 2;
            }

            SpawnOne(t);
            spawnedThisWave++;
        }
        else {
            // on arrête de faire spawn
            waveSpawning = false;

        }
    }

    // Update de chaque ennemi individuel
    for (int i = 0; i < enemyCapacity; ++i) {
        Enemy* e = &enemies[i];
        if(!enemies)continue;
        if (e->alive || e->state == ENEMY_DYING) {
            Enemy_Update(e);
        }
    }
}


// Le cerveau de l'ennemi
void Enemy_Update(Enemy *e){
    if (e->type == ALLY_RED_ARCHER || ALLY_BLUE_ARCHER == e->type) {
        AttackArcher(e);
        return;
    }
    SelectTargetTower(e);
    switch(e->state){
        case ENEMY_WALKING:
            Enemy_Move(e);
            break;
        case ENEMY_ATTACK01:
            Enemyattack(e);
            break;
        case ENEMY_ATTACK02:
            Enemyattack(e);
            break;
        case ENEMY_DYING:
            EnemyDie(e);
            break;
        case ENEMY_HURT:
            break;
        case ENEMY_IDLE:
            break;
        default:
            break;
    }
}

void Enemy_Draw(void) {
    if (!enemies)return;

    for (int i = 0; i < enemyCapacity; ++i) {
        Enemy* e = &enemies[i];
        e->timer += GetFrameTime()*5;
        if (e->alive){
            int dim = enemyTypeTextureSquareDimentions[e->type];
            // Animation : on choisit l'image de la spritesheet selon le timer
            int frameIndex = ((int)e->timer) % enemyTypeFramesPerState[e->type][e->state];
            Rectangle source;
            Rectangle dest;
            if (e->type == ALLY_PENGU) {
                float dim1 = dim;
                float dim2 = dim*3;
                source = (Rectangle){ frameIndex * dim2 + dim, e->state * dim, dim2, dim1 };
                dest = (Rectangle){ e->position.x, e->position.y, e->maxHp*3, e->maxHp };
            }
            else {
                source = (Rectangle){ frameIndex * dim, e->state * dim, dim, dim };
                dest = (Rectangle){ e->position.x, e->position.y, 100*2, 100*2 };
            }
            Enemy *target = Enemy_GetById(e->enemy_id);

            // Gestion de la direction (gauche/droite) pour regarder la cible
            if (target != NULL) {
                //  Regarder l'unité ennemie
                if (target->position.x < e->position.x) source.width = -source.width;
            }
            else if (e->cible != NULL) {
                //  Regarder la tour
                if (e->cible->position.x < e->position.x) source.width = -source.width;
            }
            else {
                // en cas d'absence d'une cible
                // pour l'Archer Rouge : regarder vers la gauche par défaut
                if (e->type == ALLY_RED_ARCHER) {
                    source.width = -source.width;
                }
            }
            DrawTexturePro(e->texture, source, dest, (Vector2){100,100}, 0, WHITE);
        }
    }
}


void Enemy_Move(Enemy *e) {

    float dt = GetFrameTime();

    // Calculer la direction vers la cible
    Tower *target = e->cible;
    if (target==NULL) return;
    Vector2 dir = { target->position.x- e->position.x, target->position.y - e->position.y };
    float distSq = dir.x * dir.x + dir.y * dir.y;

    float dist = sqrtf(distSq);
    float stopDistance = (target->type == TOWER_KING) ? 70.0f : 30.0f; //Distance d'arret

    // Normaliser la direction (uniquement si la distance est > 0)
    if (dist > stopDistance) {
        dir.x /= dist;
        dir.y /= dist;
    } else {
        // La cible est déjà atteinte ou très proche
        e->state = ENEMY_ATTACK01;
        e->texture = enemyTextures[e->type][ENEMY_ATTACK01];

        return;
    }

    // Déplacer vers la cible (mouvement indépendant du framerate)
    float distanceToMove = e->speed * dt * 50.0f; // Multiplier par une constante pour donner une vitesse raisonnable (50.0f ici)
    e->position.x += dir.x * distanceToMove;
    e->position.y += dir.y * distanceToMove;

    // --- ALGORITHME DE SÉPARATION (BOIDS) ---
    // Pour éviter que les ennemis s'empilent tous au même point
    float separationForce = 1.0f; // Facteur pour la force de séparation
    float minSeparationDistSq = 50.0f * 50.0f; // Distance de séparation (ajuster au besoin)

    for (int i = 0; i < enemyCapacity; i++) {
        Enemy* other = &enemies[i];
        if (other == e || !other->alive || other->state == ENEMY_DYING) continue;
        if (other->type == ALLY_RED_ARCHER || ALLY_BLUE_ARCHER == other->type) continue;

        // Calculer la distance entre les centres des ennemis
        Vector2 diff = { e->position.x - other->position.x, e->position.y - other->position.y };
        float centerDistSq = diff.x * diff.x + diff.y * diff.y;

        if (centerDistSq < minSeparationDistSq && centerDistSq > FLT_EPSILON) {
            float centerDist = sqrtf(centerDistSq);


            // Calculer la force de répulsion
            float pushAmount = (1.0f - (centerDist / sqrtf(minSeparationDistSq))) * separationForce * dt * 50.0f;


            // Normaliser la direction de la répulsion
            diff.x /= centerDist;
            diff.y /= centerDist;

            // Appliquer la répulsion (pousser les deux ennemis pour une meilleure séparation)
            e->position.x += diff.x * pushAmount;
            e->position.y += diff.y * pushAmount;


            // Pousser l'autre ennemi aussi (moins fort, par exemple)
            if (other->state == ENEMY_WALKING) {
                other->position.x -= diff.x * pushAmount * 0.5f;
                other->position.y -= diff.y * pushAmount * 0.5f;
            }

        }
    }
}

void Enemyattack(Enemy *e){
    Tower *target = e->cible;
    if (target == NULL) {
        // Attaque d'une unité
        if (e->enemy_id != 0) {
            Enemy *mechant = Enemy_GetById(e->enemy_id);


            Vector2 dir = { mechant->position.x - e->position.x, mechant->position.y - e->position.y };
            float distSq = dir.x * dir.x + dir.y * dir.y;
            float dist = sqrtf(distSq);

            if (1 == ((int)e->timer) % enemyTypeFramesPerState[e->type][e->state]) {
                e->timer++;
                Enemy_Damage(mechant, e->damage);
            }
            float walkAgainDistance = (target->type == TOWER_KING) ? 90.0f : 50.0f;

            if(dist > walkAgainDistance){
                e->state = ENEMY_WALKING;
                e->texture = enemyTextures[e->type][ENEMY_WALKING];
            }
        }
    }else {
        // Attaque d'une tour
        Vector2 dir = { target->position.x - e->position.x, target->position.y - e->position.y };
        float distSq = dir.x * dir.x + dir.y * dir.y;
        float dist = sqrtf(distSq);

        if (1 == ((int)e->timer) % enemyTypeFramesPerState[e->type][e->state]) {
            e->timer++;
            DamageTower(e->cible, e->damage); // Appelle tower.c
        }

        float walkAgainDistance = (target->type == TOWER_KING) ? 90.0f : 50.0f;

        if(dist > walkAgainDistance){
            e->state = ENEMY_WALKING;
            e->texture = enemyTextures[e->type][ENEMY_WALKING];
        }
    }

}

void EnemyDie(Enemy *e) {

    int framesTotal = enemyTypeFramesPerState[e->type][e->state];
    // On laisse l'animation de mort se finir avant de faire disparaitre
    if ((e->timer - e->deathStartTime) >= framesTotal) {

        if (e->alive) {
            e->alive = false; // L'ennemi est officiellement mort



            if (e->type < 3) {
                enemy_vivant--;
            }
            e->deathStartTime = 0;
            // Récompense en or pour celui qui a tué (player.c)
            Player* cible = e->player ? GetPlayer1() : GetPlayer2();
            AddGold(cible, 20+ 5 * waveIndex);
        }
    }
}

void DespawnUnit(Enemy *e) {
    if (!e) return;

    // On coupe court à toute logique : il n'existe plus.
    e->alive = false;
    e->state = ENEMY_IDLE;
    e->cible = NULL;

    // Remise à zéro propre de la case mémoire pour éviter des bugs futurs
    // (Optionnel mais recommandé si tu réutilises les slots rapidement)
    e->id = 0;
}

Enemy *Enemy_GetById(int id) {
    if (!enemies) return NULL; // Sécurité si le tableau n'est pas init

    for (int i = 0; i < enemyCapacity; i++) {
        // On vérifie si l'ennemi est en vie (ou en train de mourir) ET si l'ID correspond
        if (enemies[i].id == id && (enemies[i].alive || enemies[i].state == ENEMY_DYING)) {
            return &enemies[i];
        }
    }
    return NULL; // Pas trouvé
}

void ResetWave() {
    if (enemies != NULL) {
        free(enemies);
        enemies = NULL;
    }


    waveIndex = 0;
    waveSpawning = false;
    enemiesPerWave = 5;
    spawnedThisWave = 0;
    enemy_vivant = 0;
    wavetimer = 15.0f;
    spawnTimer = 0.0f;
    nextEnemyId = 1;

    printf("Wave system fully reset.\n");
}

void IncreaseUnitHp(int playerid,int type, int amount) {
    player_unit_hp[playerid][type] += amount;
}