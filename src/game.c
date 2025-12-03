#include <stdio.h>
#include <stdlib.h>
#include "../include/game.h"
#include "../include/node.h"

void init_game(GameState *game){
    for(int i=1; i<=24; i++){
        for(int j=1; j<=24; j++){
            game->nodeboard[i][j] = createNode(i,j);
        }
    }
    game->gameover = 0;
}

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
        game->nodeboard[r+1][c+1]->player = 1;
    }
    else{
        game->board[r][c] = BLACK_PEG;
        game->nodeboard[r+1][c+1]->player = 2;
    }
    printf("Placed at (%d, %d)\n", r, c);
    
    setLink(game->nodeboard[r+1][c+1], game->nodeboard);
    
    int wincheck = checkWin(game->nodeboard[r+1][c+1], game->nodeboard, game->nodeboard[r+1][c+1]->player);
    if(wincheck==1){
        if(game->current_turn == RED){
            printf("RED WINS!\n");
        }
        else{
            printf("BLACK WINS!\n");
        }
        game->gameover = 1;
        return;
    }

    if(game->current_turn == RED){
        game->current_turn = BLACK;
    }
    else{
        game->current_turn = RED;
    }
}