/*
#include "raylib.h"
#include <math.h>

#define ATTACK_RANGE 50
#define ATTACK_DAMAGE 2      
#define MAX_HEALTH 100
// dimension de la fenetre 
#define SCREEN_WIDTH 1600
#define SCREEN_HEIGHT 900
#define ASSET_PATH "C:/Users/dell/Desktop/vscode raylib/" //adresse des fichiers maps et soldats 

typedef struct Soldier {
    Vector2 position;
    int health;
    bool isAlive;
    bool isAttacking;
    Texture2D texture;
} Soldier;

//calcule de la distance entre les deux soldats pour la comparer avec le range d'attack , comme ça on sait qu'on le soldat rouge change de l'etat run à l'etat attack
float CalculateDistance(Vector2 a, Vector2 b) {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    return sqrtf(dx * dx + dy * dy);
}

*/
/*int main(void) {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "1 Rouge vs 1 Bleu");
    
    
    Texture2D mapTexture = LoadTexture(ASSET_PATH "mapv2.png");
    Texture2D warriorRun = LoadTexture(ASSET_PATH "Warrior_Run.png");
    Texture2D warriorAttack = LoadTexture(ASSET_PATH "Warrior_Attack1.png");
    
    //definir l'etat de soldat rouge (position ,vivre ou mort,run ou bien attack ,health)
    Soldier redSoldier = {.position = {150, SCREEN_HEIGHT/2},.health = MAX_HEALTH,.isAlive = true,.isAttacking = false,.texture = warriorRun};
    
    //de meme pour le soldat blue mais avec une position aleatoir sur le maps (c'est pour avoir le comportement du rouge selon la position du blue)
    Soldier blueSoldier = {.position = {GetRandomValue(500, SCREEN_WIDTH),GetRandomValue(100, SCREEN_HEIGHT)},.health = MAX_HEALTH,.isAlive = true,.isAttacking = false,.texture = warriorRun};
    
    
    int currentFrame = 0;//indice de frame afficher 
    int frameCounter = 0;//il compte quand on pass à la frame suivant
    int animationDelay = 4; //affiche la frame 4 fois avant de passer  à la suivante 
    
    SetTargetFPS(60); //nombre d'images par seconds 
    
    while (!WindowShouldClose()) { // chaque boucle while represent un frame affichée à l'écran.
        frameCounter++;
        if (frameCounter >= animationDelay) {
            frameCounter = 0;
            currentFrame = (currentFrame + 1) % 6; // pour avoir une boucle de type 1->2->3->4->5->6->0 ....
        }
        
        
        if (redSoldier.isAlive) { //si le soldat rouge est en vie
            //calcule de vecteur qui vas de soldat rouge vers le soldat blue 
            Vector2 direction = {blueSoldier.position.x - redSoldier.position.x,blueSoldier.position.y - redSoldier.position.y};
            //calcule de la norme du vecteur 
            float length = sqrtf(direction.x * direction.x + direction.y * direction.y);
            //rendre le vecteur de norme 1 pour que la vitesse du joueur ne change pas selon la distance entre eux (voir la suite du code ...)
            if (length > 0) {
                direction.x /= length;
                direction.y /= length;
            }
            float distance = CalculateDistance(redSoldier.position, blueSoldier.position);
            //si la distance entre les deux soldats inferieur a range d'attack et si le soldat bleu est en vie => en change l'etat de rouge en attack et en diminue la health du soldat blue  

            if (distance <= ATTACK_RANGE && blueSoldier.isAlive) {
                redSoldier.isAttacking = true;
                redSoldier.texture = warriorAttack;
                blueSoldier.health -= ATTACK_DAMAGE;
                if (blueSoldier.health <= 0) {//si la health du blue devient negative en change sont etat en mort 
                    blueSoldier.health = 0;
                    blueSoldier.isAlive = false;
                }
            } else {
                // si la condition suivant n'est pas vrai : la distance entre les deux soldats inferieur a range d'attack et si le soldat bleu est en vie
                //le soldat roue vas se diriger vers le soldat blue 
                redSoldier.isAttacking = false;
                redSoldier.texture = warriorRun;
                if (blueSoldier.isAlive) {
                    
                    redSoldier.position.x += direction.x * 3;  //le soldat rouge avance 3 pixels selon l'axe (ox)
                    redSoldier.position.y += direction.y * 3;  //le soldat rouge avance 3 pixels selon l'axe (oy)
                }
            }
        }
        BeginDrawing();//on commence la partie du dessin du code d'avant 
        ClearBackground(BLACK); // on commence par le dessin d'une backgroud noir 
        if (mapTexture.id != 0) {// si le code arriver à lire la maps alors ...
            DrawTexturePro(
                mapTexture,
                (Rectangle){0, 0, (float)mapTexture.width, (float)mapTexture.height},
                (Rectangle){0, 0, (float)SCREEN_WIDTH, (float)SCREEN_HEIGHT},
                (Vector2){0, 0},
                0.0f,
                WHITE
            );//dessin de la maps sous la taille de la fenetre sans aucun rotation et sans aucun filtre (WHITE)
        } else {
            DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, DARKGREEN);
        }
        
       
        if (blueSoldier.isAlive) {
            //la premiere frame est toujour afficher 
            Rectangle blueSource = {0, 0, 192, 192}; // les dimonsions des frames commence de position (x,y)=(0,0) et de largeur 192 et de longueur 192
            Rectangle blueDest = {blueSoldier.position.x,blueSoldier.position.y,192 * 0.8f,192 * 0.8f}; // en diminue la dimonsions du soldat 
            Vector2 blueOrigin = {96 * 0.8f, 96 * 0.8f};
            
            float directionX = redSoldier.position.x - blueSoldier.position.x;
            //la partie suivant c'est pour que le soldat bleu voie vers le soldat rouge
            if (directionX < 0) {
                blueSource.width = -192;
                blueSource.x = 192;
            } else {
                blueSource.width = 192;
                blueSource.x = 0;
            }
            DrawTexturePro(blueSoldier.texture, blueSource, blueDest, blueOrigin, 0.0f, BLUE);//dessin du soldat avec un filtre BLUE 
        }
        if (redSoldier.isAlive) {
            //presque pareille de la partie d'avant 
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
        EndDrawing();//la fin du dessin 
    }
    //liberer la memoire reserver 
    UnloadTexture(mapTexture);
    UnloadTexture(warriorRun);
    UnloadTexture(warriorAttack);
    CloseWindow(); //fermeture de la fenetre 
    return 0;
}
*/