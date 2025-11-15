#include <stdio.h>
#include "../include/game.h"

#include "../include/board.h"

void print_board(GameState *game){
    for(int r = 0; r < BOARD_SIZE; r++){
        for(int c = 0; c < BOARD_SIZE; c++){
            if(game->board[r][c] == EMPTY){
                printf(". ");
            }
            else if(game->board[r][c] == RED_PEG){
                printf("R ");
            }
            else if(game->board[r][c] == BLACK_PEG){
                printf("B ");
            }
        }
        printf("\n");
    }
}

