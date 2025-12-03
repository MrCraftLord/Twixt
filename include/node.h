#ifndef NODE_H
#define NODE_H

typedef struct _Node{
    int x;
    int y;
    int player;
    int neighbours[8];
}Node;

Node* createNode(int xcoord, int ycoord);
int areNodesLinked(Node *a, Node *b);
int checkBlock(Node *a, int i, Node *board[25][25]);
void setLink(Node *a, Node *board[25][25]);
int checkWin(Node *a, Node *board[25][25], int player);
int checkWinP1(Node *a, Node *board[25][25], int miny, int maxy, int alreadyChecked[25][25]);
int checkWinP2(Node *a, Node *board[25][25], int minx, int maxx, int alreadyChecked[25][25]);

#endif