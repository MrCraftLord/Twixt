#ifndef GAME_H
#define GAME_H
#define BOARD_SIZE 24
#include "node.h"

typedef enum _PlayerTurn{
  RED,
  BLACK
}PlayerTurn;

typedef enum _NodeState{
  EMPTY,
  RED_PEG,
  BLACK_PEG
}NodeState;

typedef struct _GameState{
NodeState board[BOARD_SIZE][BOARD_SIZE];
Node* nodeboard[25][25];
PlayerTurn current_turn;
int gameover;
}GameState;

void place_peg(GameState *game, int r, int c);
void init_game(GameState *game);

#endif