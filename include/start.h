#ifndef START_H
#define START_H

typedef enum {
    STATE_MENU,
    STATE_GAME,
    STATE_GAME_OVER
} GameState;
void StartGame(void);

#endif
