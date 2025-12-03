#include <stdio.h>
#include <string.h>

#include "../include/game.h"
#include "../include/board.h"  

int main() {
    GameState game;
    for (int r = 0; r <BOARD_SIZE; r++) {
        for (int c = 0 ; c < BOARD_SIZE; c++) {
            game.board[r][c] = EMPTY;
        }
    }
    game.current_turn = RED;
    init_game(&game);
    
    char input[100];
    while (1) {

        print_board(&game);
        
        if(game.gameover==1){
            printf("Game Over!\n");
            break;
        }

        if (game.current_turn == RED) {
            printf("RED's turn ");
        } 
        else {
            printf("BLACK's turn ");
        }
        fgets(input, sizeof(input), stdin);
        char cmd[10];
        int r, c;
        if (sscanf(input, "%s %d %d", cmd, &r, &c) == 3) {
            if (strcmp(cmd, "place") == 0) {
                place_peg(&game, r, c);
            } 
            else {
                printf("Invalid command.\n");
            }
        } 
        else {
            printf("Invalid command format.\n");
        }
    }
    return 0;
}