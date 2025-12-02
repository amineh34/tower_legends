#include "raylib.h"
#include <math.h>

#define ATTACK_RANGE 50
#define ATTACK_DAMAGE 2      
#define MAX_HEALTH 100
#define SCREEN_WIDTH 1600
#define SCREEN_HEIGHT 900
#define ASSET_PATH "C:/Users/dell/Desktop/vscode raylib/"

typedef struct Soldier {
    Vector2 position;
    int health;
    bool isAlive;
    bool isAttacking;
    Texture2D texture;
} Soldier;


float CalculateDistance(Vector2 a, Vector2 b) {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    return sqrtf(dx * dx + dy * dy);
}

int main(void) {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "1 Rouge vs 1 Bleu");
    
    
    Texture2D mapTexture = LoadTexture(ASSET_PATH "mapv2.png");
    Texture2D warriorRun = LoadTexture(ASSET_PATH "Warrior_Run.png");
    Texture2D warriorAttack = LoadTexture(ASSET_PATH "Warrior_Attack1.png");
    
    
    Soldier redSoldier = {.position = {150, SCREEN_HEIGHT/2},.health = MAX_HEALTH,.isAlive = true,.isAttacking = false,.texture = warriorRun};
    
    
    Soldier blueSoldier = {.position = {GetRandomValue(500, SCREEN_WIDTH),GetRandomValue(100, SCREEN_HEIGHT)},.health = MAX_HEALTH,.isAlive = true,.isAttacking = false,.texture = warriorRun};
    
    
    int currentFrame = 0;
    int frameCounter = 0;
    int animationDelay = 4;  
    
    SetTargetFPS(60);
    
    while (!WindowShouldClose()) {
        frameCounter++;
        if (frameCounter >= animationDelay) {
            frameCounter = 0;
            currentFrame = (currentFrame + 1) % 6;
        }
        
        
        if (redSoldier.isAlive) {
            Vector2 direction = {blueSoldier.position.x - redSoldier.position.x,blueSoldier.position.y - redSoldier.position.y};
            float length = sqrtf(direction.x * direction.x + direction.y * direction.y);
            if (length > 0) {
                direction.x /= length;
                direction.y /= length;
            }
            float distance = CalculateDistance(redSoldier.position, blueSoldier.position);
            if (distance <= ATTACK_RANGE && blueSoldier.isAlive) {
                redSoldier.isAttacking = true;
                redSoldier.texture = warriorAttack;
                blueSoldier.health -= ATTACK_DAMAGE;
                if (blueSoldier.health <= 0) {
                    blueSoldier.health = 0;
                    blueSoldier.isAlive = false;
                }
            } else {
                redSoldier.isAttacking = false;
                redSoldier.texture = warriorRun;
                if (blueSoldier.isAlive) {
                    
                    redSoldier.position.x += direction.x * 3;  
                    redSoldier.position.y += direction.y * 3;
                }
            }
        }
        BeginDrawing();
        ClearBackground(BLACK);
        if (mapTexture.id != 0) {
            DrawTexturePro(
                mapTexture,
                (Rectangle){0, 0, (float)mapTexture.width, (float)mapTexture.height},
                (Rectangle){0, 0, (float)SCREEN_WIDTH, (float)SCREEN_HEIGHT},
                (Vector2){0, 0},
                0.0f,
                WHITE
            );
        } else {
            DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, DARKGREEN);
        }
        
       
        if (blueSoldier.isAlive) {
            Rectangle blueSource = {0, 0, 192, 192};
            Rectangle blueDest = {blueSoldier.position.x,blueSoldier.position.y,192 * 0.8f,192 * 0.8f};
            Vector2 blueOrigin = {96 * 0.8f, 96 * 0.8f};
            
            float directionX = redSoldier.position.x - blueSoldier.position.x;
            if (directionX < 0) {
                blueSource.width = -192;
                blueSource.x = 192;
            } else {
                blueSource.width = 192;
                blueSource.x = 0;
            }
            DrawTexturePro(blueSoldier.texture, blueSource, blueDest, blueOrigin, 0.0f, BLUE);
        }
        if (redSoldier.isAlive) {
            Rectangle redSource = {currentFrame * 192, 0, 192, 192};
            Rectangle redDest = {redSoldier.position.x,redSoldier.position.y,192 * 0.8f,192 * 0.8f};
            Vector2 redOrigin = {96 * 0.8f, 96 * 0.8f};
            float directionX = blueSoldier.position.x - redSoldier.position.x;
            if (directionX < 0) {
                redSource.width = -192;
                redSource.x = (currentFrame + 1) * 192;
            } else {
                redSource.width = 192;
                redSource.x = currentFrame * 192;
            }
            DrawTexturePro(redSoldier.texture, redSource, redDest, redOrigin, 0.0f, RED);
        }
        EndDrawing();

    }
    
    UnloadTexture(mapTexture);
    UnloadTexture(warriorRun);
    UnloadTexture(warriorAttack);
    CloseWindow();
    return 0;
}