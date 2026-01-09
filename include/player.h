#ifndef PLAYER_H
#define PLAYER_H

#include <raylib.h>
#include "tower.h"

#define MAX_TOWERS 6
#define STARTING_GOLD 300
#define STARTING_LIVES 500

typedef enum {
    PLAYER_1 = 0,
    PLAYER_2 = 1
} PlayerID;

typedef struct {
    PlayerID id;
    int gold;   //Argent du joueur
    int lives;  //Vies restantes
    bool isAlive;   //État du joueur

    //Tableau des tours possédées par le joueur 
    Tower towers[MAX_TOWERS];
    int towerCount;  //Nombre de tour active
} Player;

//Fonctions d'initialisation 
Player InitPlayer(PlayerID id);
void ResetPlayer(Player* player);

//Gestion de l'économie 
void AddGold(Player* player, int amount);
bool SpendGold(Player* player, int amount);
bool CanAffordTower(Player* player, TowerType type);

//Gestion des vies
void LoseLife(Player* player, int amount);

//Gestion des tours
bool BuyTower(Player* player, TowerType type, Vector2 position, Texture2D texture);
void UpdatePlayerTowers(Player* player, float deltaTime);
void DrawPlayerTowers(Player* player);
void CheckDestroyedTowers(Player* player);
Tower* GetPlayerTower(Player* player, int index);
Tower* GetKingTower(Player* player);

//Interface utilisateur
void DrawPlayerHUD(Player* player, Vector2 position);

Player* GetPlayer1(void);
Player* GetPlayer2(void);

#endif 