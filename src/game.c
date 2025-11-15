#include <stdio.h>
#include "../include/game.h"

void place_peg(GameState *game, int r, int c){
    if(r < 0 || r >= BOARD_SIZE || c < 0 || c >= BOARD_SIZE){
        printf("Invalid move: out of bounds.\n");
        return;
    }
    if(game->board[r][c] != EMPTY){
        printf("Invalid move: cell already occupied.\n");
        return;
    }
    if(game->current_turn == RED){
        game->board[r][c] = RED_PEG;
    }
    else{
        game->board[r][c] = BLACK_PEG;
    }
    printf("Placed at (%d, %d)\n", r, c);

    if(game->current_turn == RED){
        game->current_turn = BLACK;
    }
    else{
        game->current_turn = RED;
    }
}
