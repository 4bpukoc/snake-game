#include <iostream>
#include <conio.h>   // _kbhit(), _getch()  — Windows / Visual Studio
#include <windows.h> // Sleep()
using namespace std;

bool gameOver;
const int width = 20;
const int height = 20;
int x, y;            // snake head position
int fruitX, fruitY;  // fruit position
int score;
int tailX[100], tailY[100]; // the snake's body segments
int nTail;                   // how many segments long the tail is
enum eDirection { STOP = 0, LEFT, RIGHT, UP, DOWN };
eDirection dir;

void Setup()
{
    gameOver = false;
    dir = STOP;
    x = width / 2;          // start head in the middle
    y = height / 2;
    fruitX = rand() % width; // drop the first fruit somewhere
    fruitY = rand() % height;
    score = 0;
    nTail = 0;
}

void Draw()
{
    system("cls"); // clear the console each frame

    // top wall
    for (int i = 0; i < width + 2; i++)
        cout << "#";
    cout << endl;

    // field
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            if (j == 0)
                cout << "#"; // left wall

            if (i == y && j == x)
                cout << "O"; // head
            else if (i == fruitY && j == fruitX)
                cout << "F"; // fruit
            else
            {
                bool printTail = false;
                for (int k = 0; k < nTail; k++)
                {
                    if (tailX[k] == j && tailY[k] == i)
                    {
                        cout << "o"; // tail segment
                        printTail = true;
                    }
                }
                if (!printTail)
                    cout << " ";
            }

            if (j == width - 1)
                cout << "#"; // right wall
        }
        cout << endl;
    }

    // bottom wall
    for (int i = 0; i < width + 2; i++)
        cout << "#";
    cout << endl;

    cout << "Score:" << score << endl;
    cout << "(w a s d to move, x to quit)" << endl;
}

void Input()
{
    if (_kbhit()) // only read if a key was actually pressed
    {
        switch (_getch())
        {
        case 'a': dir = LEFT;  break;
        case 'd': dir = RIGHT; break;
        case 'w': dir = UP;    break;
        case 's': dir = DOWN;  break;
        case 'x': gameOver = true; break;
        }
    }
}

void Logic()
{
    // --- shuffle the tail: each segment takes the spot of the one ahead ---
    int prevX = tailX[0];
    int prevY = tailY[0];
    int prev2X, prev2Y;
    tailX[0] = x; // first segment follows the head
    tailY[0] = y;
    for (int i = 1; i < nTail; i++)
    {
        prev2X = tailX[i];
        prev2Y = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }

    // --- move the head ---
    switch (dir)
    {
    case LEFT:  x--; break;
    case RIGHT: x++; break;
    case UP:    y--; break;
    case DOWN:  y++; break;
    default: break;
    }

    // --- hit a wall? game over ---
    if (x >= width || x < 0 || y >= height || y < 0)
        gameOver = true;

    // --- ran into your own tail? game over ---
    for (int i = 0; i < nTail; i++)
        if (tailX[i] == x && tailY[i] == y)
            gameOver = true;

    // --- ate the fruit? grow + new fruit + score ---
    if (x == fruitX && y == fruitY)
    {
        score += 10;
        fruitX = rand() % width;
        fruitY = rand() % height;
        nTail++;
    }
}

int main()
{
    Setup();
    while (!gameOver)
    {
        Draw();
        Input();
        Logic();
        Sleep(100); // slows the game down (lower = faster)
    }
    cout << "Game Over! Final score: " << score << endl;
    return 0;
}
