#ifndef GAME_H
#define GAME_H
#include "raylib.h"
#include "player.h"


void InitGame(void);
void UpdateGame(void);
void DrawGame(void);
void CleanupGame(void);

Player* GetPlayer1(void);
Player* GetPlayer2(void);

#endif
