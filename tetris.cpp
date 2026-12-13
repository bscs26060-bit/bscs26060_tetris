
#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;
Picture img;

// apprearence
const int ROWS = 20;
const int COLS = 10;
const int CELL = 25;
const int BOARD_X = 25;
const int BOARD_Y = 70;
int board[ROWS][COLS];

// Seven Tetris shapes
const int shapes[7][4][4] =
{
    {
        {0,0,0,0},
        {1,1,1,1},
        {0,0,0,0},
        {0,0,0,0}
    },

    {
        {0,0,0,0},
        {0,1,1,0},
        {0,1,1,0},
        {0,0,0,0}
    },

    {
        {0,1,0,0},
        {1,1,1,0},
        {0,0,0,0},
        {0,0,0,0}
    },

    {
        {0,1,1,0},
        {1,1,0,0},
        {0,0,0,0},
        {0,0,0,0}
    },

    {
        {1,1,0,0},
        {0,1,1,0},
        {0,0,0,0},
        {0,0,0,0}
    },

    {
        {1,0,0,0},
        {1,1,1,0},
        {0,0,0,0},
        {0,0,0,0}
    },

    {
        {0,0,1,0},
        {1,1,1,0},
        {0,0,0,0},
        {0,0,0,0}
    }
};

// Current piece
int piece[4][4];
int pieceX = 3;
int pieceY = 0;
int pieceColor = 1;
bool gameOver = false;
double lastFallTime = 0;

// RGB colours
const int colors[8][3] = 
{
    {20,20,30}, //navy
    {0,220,220},//cyan
    {240,220,0},//yellow
    {170,0,220},//purple
    {0,220,0},//green
    {220,0,0},//red
    {0,80,220},//blue
    {240,130,0}//orange
};
void drawPiece();
// Drawing sahpes parts
void drawRect(int x, int y, int w, int h, int r, int g, int b) 
{
    int py = y;
    while (py < y + h) 
    {
        int px = x;
        while (px < x + w)
         {
            if (px >= 0 && px < img.W && py >= 0 && py < img.H)
            {
                img.pic[py][px][0] = r;
                img.pic[py][px][1] = g;
                img.pic[py][px][2] = b;
            }
            px++;
        }
        py++;
    }
}
// Draw  cells of the shapes
void drawCell(int row, int col, int color)
 {
    int x = BOARD_X + col * CELL;
    int y = BOARD_Y + row * CELL;
    drawRect(x + 1, y + 1,CELL - 2, CELL - 2,colors[color][0], colors[color][1], colors[color][2]);
}
// Clear screen after the first fall
void clearScreen() 
{
    int y = 0;
    while (y < img.H) 
    {
        int x = 0;
        while (x < img.W) 
        {
            img.pic[y][x][0] = 20;
            img.pic[y][x][1] = 20;
            img.pic[y][x][2] = 30;
            x++;
        }
        y++;
    }
}

// starting
void initializeBoard() 
{
    int row = 0;
    while (row < ROWS)
     {
        int col = 0;
        while (col < COLS) 
        {
            board[row][col] = 0;
            col++;
        }
        row++;
    }
}

// Draw board
void drawBoard() 
{
    int row = 0;
    while (row < ROWS) 
    {
        int col = 0;
        while (col < COLS) 
        {
            if (board[row][col] == 0) 
            {
                drawRect(BOARD_X + col * CELL + 1,
                         BOARD_Y + row * CELL + 1,
                         CELL - 2, CELL - 2,
                         35, 35, 50);
            }
            else 
            {
                drawCell(row, col, board[row][col]);
            }
            col++;
        }
        row++;
    }
}

// Draw complete screen
void drawGame() 
{
    clearScreen();
    drawBoard();

    if (!gameOver)
    {
        drawPiece();
    }
    // Board borders
    drawRect(BOARD_X - 3, BOARD_Y - 3, COLS * CELL + 6, 3, 150, 150, 150);

    drawRect(BOARD_X - 3, BOARD_Y + ROWS * CELL, COLS * CELL + 6, 3, 150, 150, 150);

    drawRect(BOARD_X - 3, BOARD_Y - 3, 3, ROWS * CELL + 6, 150, 150, 150);

    drawRect(BOARD_X + COLS * CELL, BOARD_Y - 3, 3, ROWS * CELL + 6, 150, 150, 150);
}
// Check collision
bool checkCollision(int newX, int newY,int testPiece[4][4]) 
{
    int row = 0;
    while (row < 4) 
    {
        int col = 0;
        while (col < 4) 
        {
            if (testPiece[row][col] == 1) 
            {
                int x = newX + col;
                int y = newY + row;
                if (x < 0 || x >= COLS || y >= ROWS)
                {
                    return true;
                }
                if (y >= 0 && board[y][x] != 0) 
                {
                    return true;
                }
            }
            col++;
        }
        row++;
    }
    return false;
}
// Generate random piece
void spawnPiece() 
{
    int type = rand() % 7;
    pieceColor = type + 1;
    int row = 0;
    while (row < 4) 
    {
        int col = 0;
        while (col < 4) 
        {
            piece[row][col] = shapes[type][row][col];
            col++;
        }
        row++;
    }
    pieceX = 3;
    pieceY = 0;
    if (checkCollision(pieceX, pieceY, piece)) {
        gameOver = true;
    }
}

// Move piece
void movePiece(int dx, int dy) 
{
    if (!checkCollision(pieceX + dx, pieceY + dy, piece)) 
    {
        pieceX += dx;
        pieceY += dy;
    }
}
// Rotate piece
void rotatePiece() 
{
    int temp[4][4] = {0};
    int row = 0;
    while (row < 4) 
    {
        int col = 0;
        while (col < 4) 
        {
            temp[col][3 - row] = piece[row][col];
            col++;
        }
        row++;
    }
    if (!checkCollision(pieceX, pieceY, temp)) 
    {
        row = 0;
        while (row < 4) 
        {
            int col = 0;
            while (col < 4) 
            {
                piece[row][col] = temp[row][col];
                col++;
            }
            row++;
        }
    }
}
// Draw falling piece
void drawPiece() 
{
    int row = 0;
    while (row < 4) 
    {
        int col = 0;
        while (col < 4) 
        {
            if (piece[row][col] == 1) 
            {
                int x = pieceX + col;
                int y = pieceY + row;
                if (y >= 0 && y < ROWS &&x >= 0 && x < COLS) 
                {
                    drawCell(y, x, pieceColor);
                }
            }
            col++;
        }
        row++;
    }
}

// Automatic falling
void updateGame() 
{
    if (gameOver) 
    {
        return;
    }
    double currentTime = get_time();

    if (currentTime - lastFallTime >= 0.5) 
    {
        movePiece(0, 1);
        lastFallTime = currentTime;
    }
}

int main() 
{
    img.W = 300;
    img.H = 600;

    srand((unsigned int)time(0));
    initializeBoard();
    spawnPiece();
    while (display(img, 60)) 
    {
        updateGame();
        drawGame();
    }

    return 0;
}

