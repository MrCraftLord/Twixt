#ifndef GAME_H
#define GAME_H
#define BOARD_SIZE 24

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
PlayerTurn current_turn;
}GameState;

void place_peg(GameState *game, int r, int c);

#endif

