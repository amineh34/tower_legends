
#include <arrow.h>
#include <raylib.h>
#include <wave.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdio.h>

#include "../include/wave.h"

static int playerArrowDamage[2] = {50, 50};
static const char *arrowtexture = "assets/V1/arrow.png";
Texture2D texture;
const int tailletexture = 32;

Arrow *arrows;
Rectangle arrowhitbox;

static int max_arrow_count = 50;

void LoadArrows() {
    texture = LoadTexture(arrowtexture);
}

void UnloadArrows() {
    UnloadTexture(texture);
}

int FindFreeArrow() {
    for (int i = 0; i<max_arrow_count;i++) {
        if (!arrows[i].state) {
            return i;
        }
    }
    return -1;
}

void InitArrows() {
    LoadArrows();
    arrows = (Arrow*)calloc(max_arrow_count,sizeof(Arrow));
}

void ShootArrow(Enemy *archer, Enemy *enemy) {
    int slot = FindFreeArrow();
    if (slot < 0) return;


    Arrow *arrow = &arrows[slot];
    memset(arrow,0,sizeof(Arrow));

    arrow->position.x = archer->position.x;
    arrow->position.y = archer->position.y;
    arrow->v0x = enemy->position.x - archer->position.x;
    arrow->v0y = enemy->position.y - archer->position.y - 10.0;
    arrow->velocity = (Vector2){arrow->v0x,arrow->v0y};
    arrow->damage = playerArrowDamage[archer->player];
    arrow->texture = texture;
    arrow->target = enemy;
    arrow->state = true;
    arrow->timer = 0;
}

void DrawArrows() {
    for (int i = 0; i<max_arrow_count;i++) {
        Arrow *a = &arrows[i];
        if (a->state) {
            a->angle = 90 - atan(a->velocity.x/ a->velocity.y)*RAD2DEG;
            Rectangle source  = (Rectangle){0,0,tailletexture,tailletexture};
            Rectangle dest = (Rectangle){a->position.x,a->position.y,50,50};
            DrawTexturePro(a->texture,source,dest,(Vector2){25,25},a->angle,WHITE);
        }
    }
}

void UpdateArrows() {
    for (int i = 0; i<max_arrow_count;i++) {
        Arrow *a = &arrows[i];
        if (a->state) {
            a->timer+=GetFrameTime()/3;


            Vector2 dir = { a->target->position.x - a->position.x, a->target->position.y - a->position.y };
            float distSq = dir.x * dir.x + dir.y * dir.y;

            float dist = sqrtf(distSq);

            if (dist > 10.0f) {
                a->velocity.x = a->target->position.x - a->position.x;;
                a->velocity.y = a->target->position.y - a->position.y;
                a->position.x += a->velocity.x * a->timer;
                a->position.y += a->velocity.y * a->timer;
            } else {
                // La cible est déjà atteinte ou très proche
                a->state = false;
                Enemy_Damage(a->target, a->damage);
            }



        }
    }
}

void IncreaseArrowDamage(int playerID, int amount) {
    if (playerID >= 0 && playerID < 2) {
        playerArrowDamage[playerID] += amount;
    }
}

