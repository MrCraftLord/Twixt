# Twixt (Mid Submission)

A CLI version of Twixt. You can place pegs on a 24x24 board, and the turn swaps between RED and BLACK.

## Build
Run this inside the project folder:

    gcc src/main.c src/board.c src/game.c -I include -o twixt

(On Windows this creates twixt.exe. On Linux/macOS it's just ./twixt.)

## Run
Windows:
    twixt

Linux/macOS:
    ./twixt

## How to play
Type commands like:

    place 5 10

This puts a peg at row 5, column 10.  
Turns alternate automatically after each valid move.
