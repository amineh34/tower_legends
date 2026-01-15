#include <raylib.h>
#include "player.h"
#include "tower.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "wave.h"

//Initialisation d'un joueur avec ses valeurs de départ
Player InitPlayer(PlayerID id){
    Player player = {0};
    player.id = id;
    player.gold = STARTING_GOLD;
    player.lives = STARTING_LIVES;
    player.isAlive = true;

    //Initialiser toutes les tours à NULL/inactive
    for(int i = 0; i < MAX_TOWERS; i++){
        player.towers[i] = (Tower){0};
        player.towers[i].active = false;
    }

    player.towerCount = 0;

    TraceLog(LOG_INFO, "Joueur %d initialisé avec %d gold et %d vies",
    id + 1, player.gold, player.lives);

    return player;
}

//ajouter de l'or 
void AddGold(Player* player, int amount){
    if(!player->isAlive) return;
    

    player->gold += amount;
    TraceLog(LOG_INFO, "Joueur %d: +%d gold (Total: %d)",
    player->id + 1, amount, player->gold);
}

//retirer de l'or
bool SpendGold(Player* player, int amount){
    if(!player->isAlive) return false;
    if(player->gold >= amount){
        player->gold -= amount;
        TraceLog(LOG_INFO, "Joueur %d: -%d gold (Restant: %d)",
        player->id + 1, amount, player->gold);
        return true;
    }
    TraceLog(LOG_INFO, "Joueur %d: Pas assez d'or! (Besoin: %d, Possède: %d)",
    player->id + 1, amount, player->gold);
    return false;
}

//Retirer des vies au joueur (Appelé quand la tour du Roi prend des dégâts)
void LoseLife(Player* player, int amount){
    if(!player->isAlive) return;

    player->lives -= amount;

    if(player->lives <= 0){
        player->lives = 0;
        player->isAlive = false;
        TraceLog(LOG_INFO, "Joueur %d a perdu ! Plus de vies!", player->id + 1);
    }else{
        TraceLog(LOG_INFO, "Joueur %d: -%d vies (Restant: %d)", player->id + 1, amount, player->lives);
    }
}

//Vérifier si un joueur peut acheter une tour 
bool CanAffordTower(Player* player, TowerType type){
    if(!player->isAlive) return false;
    
    int cost = GetTowerCost(type);
    return player->gold >= cost;
}

//Acheter une tour et la placer
bool BuyTower(Player* player, TowerType type, Vector2 position, Texture2D texture){
    if(!player->isAlive) return false;

    //vérifier si on a atteint la limite de tours
    if (player->towerCount >= MAX_TOWERS){
        TraceLog(LOG_INFO, "Joueur %d: Limite de tours attteinte! (%d/%d)", 
        player->id + 1, player->towerCount,MAX_TOWERS);
        return false;
    }

    int cost = GetTowerCost(type);

    //vérifier si le joueur a assez d'or (SpendGold retourne bool)
    if (!SpendGold(player, cost)){
        return false;
    }

    //Trouver un slot libre pour la tour
    for (int i = 0; i < MAX_TOWERS; i++){
        if(!player->towers[i].active){
            // On crée la tour via la fonction de tower.c
            player->towers[i] = CreateTower(type, position, player->id, texture);
            player->towerCount++;
            TraceLog(LOG_INFO, "Joueur %d: Tour %s achetée à (%.0f/%.0f)",
            player->id + 1, GetTowerStats(type).name, position.x, position.y);
            return true;
        }
    }
    //Remboursement si on arrive jusqu'ici (par sécurité)
        AddGold(player, cost);
        return false;
}

//Dessiner toutes les tours du joueur 
void DrawPlayerTowers(Player* player){
    if(!player->isAlive) return;

    //Couleur selon le joueur (bleu pour P1, Rouge pour P2)
    Color playerColor = (player->id == PLAYER_1) ? WHITE : WHITE;

    for(int i = 0; i < MAX_TOWERS; i++){
        if(player->towers[i].active){
            DrawTower(&player->towers[i], playerColor);
            DrawTowerHealthBar(&player->towers[i]);
        }
    }
}

//Dessiner les informations du joueur (HUD)
void DrawPlayerHUD(Player* player, Vector2 position){
    if(!player->isAlive){
        DrawText("DÉFAITE!", position.x, position.y, 40, RED);
        return;
    }

    //Afficher l'or
    DrawText(TextFormat("    : %d", player->gold),    
    position.x, position.y + 30, 25, GOLD);

    //Afficher les vies avec couleur dynamique
    Color livesColor = GREEN;
    if(player->lives <= 100){
        livesColor = RED;
    }
    else if(player->lives <= 500){
        livesColor = ORANGE;
    }

    DrawText(TextFormat("    : %d", player->lives),
    position.x, position.y, 25, livesColor);

    //Afficher le nombre de tours
    DrawText(TextFormat("Tours: %d/%d", player->towerCount, MAX_TOWERS),
    position.x, position.y + 60, 20, WHITE);
} 

//Obtenir une tour du joueur par index 
Tower* GetPlayerTower(Player* player, int index){
    if(index < 0 || index >= MAX_TOWERS) return NULL;
    if(!player->towers[index].active) return NULL;
    return &player->towers[index];
}

//Vérifier si une tour du joueur est détruite et l'enlever
void CheckDestroyedTowers(Player* player){
    for(int i = 0; i < MAX_TOWERS; i++){
        if(player->towers[i].active && player->towers[i].health <= 0){
            if (player->towers[i].type == TOWER_ARCHER) {
                // Si la tour meurt, on tue aussi l'archer associé (via wave.c)
                DespawnUnit(Enemy_GetById(player->towers[i].archer_id));
            }
            player->towers[i].active = false;
            player->towerCount--;
            //Si tour du ROI
            if(player->towers[i].type == TOWER_KING){
                player->isAlive = false; // Game Over
                TraceLog(LOG_INFO,"Joueur %d: Tour du ROI détruite! GAME OVER!", player->id + 1);
            }
            else{ 
                TraceLog(LOG_INFO,"Joueur %d: Tour détruite à (%.0f/%.0f)", 
                player->id + 1, player->towers[i].position.x, player->towers[i].position.y);
            }
        }
    }
}

//Réinitialiser le joueur (nouvelle partie)
void ResetPlayer(Player* player){
    player->gold = STARTING_GOLD;
    player->lives = STARTING_LIVES;
    player->isAlive = true;
    player->towerCount = 0;

    //Désactiver toutes les tours
    for(int i = 0; i < MAX_TOWERS; i++){
        player->towers[i].active = false;
    }

    TraceLog(LOG_INFO,"Joueur %d réinitialisé", player->id + 1);
}

//Obtenir la tour du ROI
Tower* GetKingTower(Player* player){
    for(int i = 0; i < MAX_TOWERS; i++){
        if(player->towers[i].active && player->towers[i].type == TOWER_KING){
            return &player->towers[i];
        }
    }
    return NULL;
}

void UpdatePlayerTowers(Player *p,float dt) {
    for(int i = 0; i < MAX_TOWERS; i++) {
        Tower *t = &p->towers[i];
        if (t->type == INIBITEUR && t->active) {
            t->timer+=dt;
            if (t->timer >4.0) {
                SpawnOneUnit(rand()%2 ? CARD_LANCER : CARD_SOLDIER, p->id, t->position);
                t->timer = 0;
            }
        }
    }
}