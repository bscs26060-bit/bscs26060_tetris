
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
bool paused = false;
int score = 0;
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

const char digitFont[10][5][4] =
{
    {"111","101","101","101","111"},
    {"010","110","010","010","111"},
    {"111","001","111","100","111"},
    {"111","001","111","001","111"},
    {"101","101","111","001","001"},
    {"111","100","111","001","111"},
    {"111","100","111","101","111"},
    {"111","001","001","001","001"},
    {"111","101","111","101","111"},
    {"111","101","111","001","111"}
};

void drawPiece();
void drawScore();
void drawMessage(const char message[], int x, int y);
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
    drawScore();

    if (!gameOver)
    {
        drawPiece();
    }
    // Board borders
    drawRect(BOARD_X - 3, BOARD_Y - 3, COLS * CELL + 6, 3, 150, 150, 150);

    drawRect(BOARD_X - 3, BOARD_Y + ROWS * CELL, COLS * CELL + 6, 3, 150, 150, 150);

    drawRect(BOARD_X - 3, BOARD_Y - 3, 3, ROWS * CELL + 6, 150, 150, 150);

    drawRect(BOARD_X + COLS * CELL, BOARD_Y - 3, 3, ROWS * CELL + 6, 150, 150, 150);

 // Display GAME OVER message
if (gameOver)
{
    drawRect(50, 275, 200, 50, 20, 20, 30);
    drawMessage("GAME OVER", 78, 290);
}

// Display PAUSED message
else if (paused)
{
    drawRect(50, 275, 200, 50, 20, 20, 30);
    drawMessage("PAUSED", 102, 290);
}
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

// Clear completed rows
void clearRows()
{
    int row = ROWS - 1;
    int cleared = 0;

    while (row >= 0)
    {
        int filled = 0;
        int col = 0;

        while (col < COLS)
        {
            if (board[row][col] != 0)
            {
                filled++;
            }
            col++;
        }
        if (filled == COLS)
        {
            cleared++;
            int r = row;
            while (r > 0)
            {
                col = 0;
                while (col < COLS)
                {
                    board[r][col] = board[r - 1][col];
                    col++;
                }
                r--;
            }
            col = 0;
            while (col < COLS)
            {
                board[0][col] = 0;
                col++;
            }
        }
        else
        {
            row--;
        }
    }

    if (cleared == 1)
        score += 100;
    else if (cleared == 2)
        score += 300;
    else if (cleared == 3)
        score += 500;
    else if (cleared == 4)
        score += 800;
}

// Fix the falling piece on the board
void lockPiece()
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
                if (y < 0)
                {
                    gameOver = true;
                }
                else
                {
                    board[y][x] = pieceColor;
                }
            }
            col++;
        }

        row++;
    }

    if (!gameOver)
    {
        clearRows();
        spawnPiece();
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

// Draw one digit
void drawDigit(int digit, int x, int y)
{
    int row = 0;
    while (row < 5)
    {
        int col = 0;

        while (col < 3)
        {
            if (digitFont[digit][row][col] == '1')
            {
                drawRect(x + col * 4,
                         y + row * 4,
                         3, 3,
                         240, 240, 240);
            }
            col++;
        }
        row++;
    }
}
// Draw letters for PAUSED and GAME OVER
const char letterFont[11][5][4] =
{
    {"110","101","100","101","110"}, // G
    {"010","101","111","101","101"}, // A
    {"101","111","111","101","101"}, // M
    {"111","100","110","100","111"}, // E
    {"111","101","101","101","111"}, // O
    {"101","101","101","101","010"}, // V
    {"110","101","110","101","101"}, // R
    {"110","101","110","100","100"}, // P
    {"101","101","101","101","111"}, // U
    {"011","100","010","001","110"}, // S
    {"110","101","101","101","110"}  // D
};

// Draw one letter
void drawLetter(char letter, int x, int y)
{
    int index = -1;

    if (letter == 'G') index = 0;
    else if (letter == 'A') index = 1;
    else if (letter == 'M') index = 2;
    else if (letter == 'E') index = 3;
    else if (letter == 'O') index = 4;
    else if (letter == 'V') index = 5;
    else if (letter == 'R') index = 6;
    else if (letter == 'P') index = 7;
    else if (letter == 'U') index = 8;
    else if (letter == 'S') index = 9;
    else if (letter == 'D') index = 10;

    if (index == -1)
    {
        return;
    }
    int row = 0;
    while (row < 5)
    {
        int col = 0;
        while (col < 3)
        {
            if (letterFont[index][row][col] == '1')
            {
                drawRect(x + col * 4, y + row * 4,
                         3, 3, 255, 255, 255);
            }
            col++;
        }
        row++;
    }
}

// Draw a complete message
void drawMessage(const char message[], int x, int y)
{
    int i = 0;

    while (message[i] != '\0')
    {
        drawLetter(message[i], x, y);
        x += 16;
        i++;
    }
}
// Display score
void drawScore()
{
    int number = score;
    int digits[10];
    int count = 0;
    if (number == 0)
    {
        digits[count] = 0;
        count++;
    }
    while (number > 0 && count < 10)
    {
        digits[count] = number % 10;
        number = number / 10;
        count++;
    }
    int x = 25;
    while (count > 0)
    {
        count--;
        drawDigit(digits[count], x, 20);
        x += 16;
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
    if (gameOver || paused)
    {
        return;
    }
    double currentTime = get_time();
    if (currentTime - lastFallTime >= 0.5)
    {
        if (!checkCollision(pieceX, pieceY + 1, piece))
        {
            pieceY++;
        }
        else
        {
            lockPiece();
        }
        lastFallTime = currentTime;
    }
}

// Restart game
void restartGame() 
{
    initializeBoard();
    score = 0;
    gameOver = false;
    paused = false;
    spawnPiece();

    lastFallTime = get_time();
}

// Handle keyboard controls
void handleInput()
{
    // Quit game
    if (is_key_pressed('Q'))
    {
        close_display();
        return;
    }

    // Restart after game over
    if (gameOver) 
    {
        if (is_key_pressed('R'))
        {
            restartGame();
        }

        return;
    }
    // Pause and resume
    if (is_key_pressed('P')) {

        paused = !paused;

        lastFallTime = get_time();
    }

    if (paused)
    {
        return;
    }

    // Move left
    if (is_key_pressed(263)) 
    {
        movePiece(-1, 0);
    }

    // Move right
    if (is_key_pressed(262))
    {
        movePiece(1, 0);
    }

    // Rotate
    if (is_key_pressed(265))
   {
        rotatePiece();
    }
    // fast drop hold button
    if (is_key_pressed(32)) 
    {
        while (!checkCollision(pieceX, pieceY + 1, piece)) 
        {
            pieceY++;
        }
        lockPiece();
        lastFallTime = get_time();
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
        handleInput();
        updateGame();
        drawGame();
    }
    return 0;
}

