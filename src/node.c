#include<stdio.h>
#include<stdlib.h>
#include"../include/node.h"

Node* createNode(int xcoord, int ycoord)
{
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->x = xcoord;
    newNode->y = ycoord;
    newNode->player = 0;
    for(int i=0; i<8; i++) newNode->neighbours[i] = 0;
    return newNode;
}

int areNodesLinked(Node *a, Node *b)
{
    int xmoves[8] = {1,2,-1,-2,-1,-2,1,2};
    int ymoves[8] = {2,1,2,1,-2,-1,-2,-1};
    for(int i=0; i<8; i++)
    {
        int bi;
        if(i<4) bi = i+4;
        else bi = i-4;
        if(a->neighbours[i] == 1 && b->neighbours[bi] == 1 && a->x + xmoves[i] == b->x && a->y + ymoves[i] == b->y)
        {
            return 1;
        }
    }
    return 0;
}

int checkBlock(Node *a, int i, Node *board[25][25])
{
    int player = a->player;
    int x = a->x;
    int y = a->y;
    int swap[8] = {0,1, 1, 0, 0, 1, 1, 0};
    int xmag[8] = {1,1,-1,-1,-1,-1, 1, 1};
    int ymag[8] = {1,1, 1, 1,-1,-1,-1,-1};
    int xcoord1[9] = { 1,2, 1,2, 1,1,1, 1,2};
    int xcoord2[9] = {-1,0,-1,0, 0,0,0,-1,0};
    int ycoord1[9] = { 0,0, 1,1,-1,0,1, 1,2};
    int ycoord2[9] = { 1,1, 2,2, 1,2,3, 0,1};
    for(int j=0; j<9; j++)
    {
        int xtrue1 = xcoord1[j];
        int xtrue2 = xcoord2[j];
        int ytrue1 = ycoord1[j];
        int ytrue2 = ycoord2[j];
        if(swap[i])
        {
            int temp1 = xtrue1;
            xtrue1 = ytrue1;
            ytrue1 = temp1;
            int temp2 = xtrue2;
            xtrue2 = ytrue2;
            ytrue2 = temp2;
        }
        xtrue1 *= xmag[i];
        xtrue2 *= xmag[i];
        ytrue1 *= ymag[i];
        ytrue2 *= ymag[i];
        if(x+xtrue1<=24&&x+xtrue1>=1&&x+xtrue2<=24&&x+xtrue2>=1&&y+ytrue1<=24&&y+ytrue1>=1&&y+ytrue2<=24&&y+ytrue2>=1)
        {
            Node* n1 = board[x+xtrue1][y+ytrue1];
            Node* n2 = board[x+xtrue2][y+ytrue2];
            int nodelink = areNodesLinked(n1,n2);
            if(((n1->player==1 && n2->player==1) || (n1->player==2 && n2->player==2))&&nodelink)
            {
                return 1;
            }
        }
    }
    return 0;
}

void setLink(Node *a, Node *board[25][25])
{
    int xmoves[8] = {1,2,-1,-2,-1,-2,1,2};
    int ymoves[8] = {2,1,2,1,-2,-1,-2,-1};

    for(int i=0; i<8; i++)
    {
        int neix = a->x + xmoves[i];
        int neiy = a->y + ymoves[i];
        if(neix<1||neix>24||neiy<1||neiy>24) continue; 
        Node *nei = board[neix][neiy];

        if((nei->player!=0)&&(nei->player==a->player))
        {
            if(!checkBlock(a,i,board))
            {
                a->neighbours[i] = 1;
                int oppi;
                if(i<4) oppi = i+4;
                else oppi = i-4;
                nei->neighbours[oppi] = 1;
            }
        }
    }
    return;
}  

int checkWin(Node *a, Node *board[25][25], int player)
{
    int alreadyChecked[25][25];
    for(int i=0; i<25; i++)
    {
        for(int j=0; j<25; j++)
        {
            alreadyChecked[i][j] = 0;
        }
    }
    int x = a->x;
    int y = a->y;
    if(player==1) return checkWinP1(a,board,y,y,alreadyChecked);
    else if(player==2) return checkWinP2(a,board,x,x,alreadyChecked);
    return -1;
}

int checkWinP1(Node *a, Node *board[25][25], int miny, int maxy, int alreadyChecked[25][25])
{
    int x = a->x;
    int y = a->y;
    int xmoves[8] = {1,2,-1,-2,-1,-2,1,2};
    int ymoves[8] = {2,1,2,1,-2,-1,-2,-1};
    if(alreadyChecked[x][y]==1)
    {
        return 0;
    } 
    else alreadyChecked[x][y] = 1;
    if(y<miny) miny = y;
    if(y>maxy) maxy = y;
    if(miny==1&&maxy==24) return 1;
    for(int i=0; i<8; i++)
    {
        if(a->neighbours[i]!=0 && (x+xmoves[i]>=1&&x+xmoves[i]<=24&&y+ymoves[i]>=1&&y+ymoves[i]<=24))
        {
            Node *nextNode = board[x+xmoves[i]][y+ymoves[i]];
            if(nextNode->player==1&&checkWinP1(nextNode,board,miny,maxy,alreadyChecked)) return 1;
        }
    }
    return 0;
}

int checkWinP2(Node *a, Node *board[25][25], int minx, int maxx, int alreadyChecked[25][25])
{
    int x = a->x;
    int y = a->y;
    int xmoves[8] = {1,2,-1,-2,-1,-2,1,2};
    int ymoves[8] = {2,1,2,1,-2,-1,-2,-1};
    if(alreadyChecked[x][y]==1)
    {
        return 0;
    } 
    else alreadyChecked[x][y] = 1;
    if(x<minx) minx = x;
    if(x>maxx) maxx = x;
    if(minx==1&&maxx==24) return 1;
    for(int i=0; i<8; i++)
    {
        if(a->neighbours[i]!=0 && (x+xmoves[i]>=1&&x+xmoves[i]<=24&&y+ymoves[i]>=1&&y+ymoves[i]<=24))
        {
            Node *nextNode = board[x+xmoves[i]][y+ymoves[i]];
            if(nextNode->player==2&&checkWinP2(nextNode,board,minx,maxx,alreadyChecked)) return 1;
        }
    }
    return 0;
}