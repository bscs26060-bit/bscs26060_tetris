
#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;
Picture img;

// apprearence
const int ROWS = 20;
const int COLS = 10;
const int CELL = 25;
const int BOARD_X = 25;
const int BOARD_Y = 70;
int board[ROWS][COLS];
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
    // Board borders
    drawRect(BOARD_X - 3, BOARD_Y - 3,COLS * CELL + 6, 3,150, 150, 150);
    drawRect(BOARD_X - 3, BOARD_Y + ROWS * CELL,COLS * CELL + 6, 3,150, 150, 150);
    drawRect(BOARD_X - 3, BOARD_Y - 3, 3, ROWS * CELL + 6, 150, 150, 150);
    drawRect(BOARD_X + COLS * CELL,BOARD_Y - 3, 3, ROWS * CELL + 6, 150, 150, 150);
}

int main() 
{
    img.W = 300;
    img.H = 600;

    initializeBoard();

    while (display(img, 60))
    {
        drawGame();
    }

    return 0;
}

