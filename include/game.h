#ifndef GAME_H
#define GAME_H
#include "raylib.h"
#include "player.h"
#include "unit.h"


void InitGame(void);
void UpdateGame(void);
void DrawGame(void);
void CleanupGame(void);
void SpawnUnit(Player* player, UnitClass unitClass, UnitRole role, Vector2 position);


//Acceder au joueur
Player* GetPlayer1(void);
Player* GetPlayer2(void);

#endif
