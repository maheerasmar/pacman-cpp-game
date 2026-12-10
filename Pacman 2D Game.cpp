#include <iostream>
#include <conio.h>
using namespace std;

const int ROWS = 15;
const int COLS = 21;

char maze[ROWS][COLS + 1] = {
    "#####################",
    "#...................#",
    "#.###...###...###...#",
    "#o#...#...#...#...#o#",
    "#.#.#.#.#.#.#.#.#.#.#",
    "#...#...#...#...#...#",
    "###.#.###.###.#.###.#",
    "#...................#",
    "#.###.#.###.#.###.#.#",
    "#...#...#...#...#...#",
    "#.#.#.#.#.#.#.#.#.#.#",
    "#o#...#...#...#...#o#",
    "#...###...#...###...#",
    "#...................#",
    "#####################"
};

int playerRow, playerCol;
int ghostRow[3], ghostCol[3];
int score, lives, powerTurns;

void resetPositions()
{
    playerRow = 13;
    playerCol = 10;

    ghostRow[0] = 7;
    ghostCol[0] = 9;
    ghostRow[1] = 7;
    ghostCol[1] = 10;
    ghostRow[2] = 7;
    ghostCol[2] = 11;
}

void resetGame()
{
    char startingMaze[ROWS][COLS + 1] = {
        "#####################",
        "#...................#",
        "#.###...###...###...#",
        "#o#...#...#...#...#o#",
        "#.#.#.#.#.#.#.#.#.#.#",
        "#...#...#...#...#...#",
        "###.#.###.###.#.###.#",
        "#...................#",
        "#.###.#.###.#.###.#.#",
        "#...#...#...#...#...#",
        "#.#.#.#.#.#.#.#.#.#.#",
        "#o#...#...#...#...#o#",
        "#...###...#...###...#",
        "#...................#",
        "#####################"
    };

    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            maze[r][c] = startingMaze[r][c];
        }
        maze[r][COLS] = '\0';
    }

    score = 0;
    lives = 3;
    powerTurns = 0;
    resetPositions();
}

void clearScreen()
{
    // Print blank lines instead of using system("cls").
    for (int i = 0; i < 28; i++)
    {
        cout << endl;
    }
}

void displayBoard()
{
    clearScreen();
    cout << "========== PAC-MAN ==========" << endl << endl;

    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            bool printed = false;

            if (r == playerRow && c == playerCol)
            {
                cout << 'C';
                printed = true;
            }

            for (int g = 0; g < 3; g++)
            {
                if (r == ghostRow[g] && c == ghostCol[g])
                {
                    if (powerTurns > 0)
                        cout << 'v';
                    else
                        cout << 'G';
                    printed = true;
                    break;
                }
            }

            if (!printed)
                cout << maze[r][c];
        }
        cout << endl;
    }

    cout << endl;
    cout << "Score: " << score << "     Lives: " << lives << endl;
    if (powerTurns > 0)
        cout << "POWER MODE! Ghosts can be eaten. Turns left: " << powerTurns << endl;
    cout << "Move: W A S D     Quit to menu: X" << endl;
}

bool isWall(int row, int col)
{
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS)
        return true;

    return maze[row][col] == '#';
}

void moveGhost(int& gRow, int& gCol, bool verticalFirst)
{
    int nextRow = gRow;
    int nextCol = gCol;

    if (verticalFirst)
    {
        if (playerRow < gRow && !isWall(gRow - 1, gCol))
            nextRow--;
        else if (playerRow > gRow && !isWall(gRow + 1, gCol))
            nextRow++;
        else if (playerCol < gCol && !isWall(gRow, gCol - 1))
            nextCol--;
        else if (playerCol > gCol && !isWall(gRow, gCol + 1))
            nextCol++;
    }
    else
    {
        if (playerCol < gCol && !isWall(gRow, gCol - 1))
            nextCol--;
        else if (playerCol > gCol && !isWall(gRow, gCol + 1))
            nextCol++;
        else if (playerRow < gRow && !isWall(gRow - 1, gCol))
            nextRow--;
        else if (playerRow > gRow && !isWall(gRow + 1, gCol))
            nextRow++;
    }

    gRow = nextRow;
    gCol = nextCol;
}

// Returns true if Pac-Man lost a life.
bool checkCollisions()
{
    for (int g = 0; g < 3; g++)
    {
        if (playerRow == ghostRow[g] && playerCol == ghostCol[g])
        {
            if (powerTurns > 0)
            {
                score = score + 200;
                ghostRow[g] = 7;
                ghostCol[g] = 9 + g;
            }
            else
            {
                lives--;
                resetPositions();
                powerTurns = 0;
                return true;
            }
        }
    }
    return false;
}

void movePlayer(char key)
{
    int newRow = playerRow;
    int newCol = playerCol;

    if (key == 'w' || key == 'W')
        newRow--;
    else if (key == 's' || key == 'S')
        newRow++;
    else if (key == 'a' || key == 'A')
        newCol--;
    else if (key == 'd' || key == 'D')
        newCol++;
    else
        return;

    if (isWall(newRow, newCol))
        return;

    playerRow = newRow;
    playerCol = newCol;

    if (maze[playerRow][playerCol] == '.')
    {
        score = score + 10;
        maze[playerRow][playerCol] = ' ';
    }
    else if (maze[playerRow][playerCol] == 'o')
    {
        score = score + 50;
        maze[playerRow][playerCol] = ' ';
        powerTurns = 10;
    }

    if (checkCollisions())
        return;

    for (int g = 0; g < 3; g++)
    {
        moveGhost(ghostRow[g], ghostCol[g], g % 2 == 0);
    }

    checkCollisions();

    if (powerTurns > 0)
        powerTurns--;
}

int countDots()
{
    int dots = 0;
    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            if (maze[r][c] == '.' || maze[r][c] == 'o')
                dots++;
        }
    }
    return dots;
}

void showInstructions()
{
    clearScreen();
    cout << "========== HOW TO PLAY ==========" << endl << endl;
    cout << "C  = Pac-Man (you)" << endl;
    cout << "G  = Ghost" << endl;
    cout << "v  = Vulnerable ghost during power mode" << endl;
    cout << ".  = Dot (10 points)" << endl;
    cout << "o  = Power pellet (50 points)" << endl;
    cout << "#  = Wall" << endl << endl;
    cout << "Use W, A, S and D to move." << endl;
    cout << "Ghosts move after every valid move you make." << endl;
    cout << "Touching a normal ghost costs one life." << endl;
    cout << "Collect a power pellet to eat ghosts for a short time." << endl;
    cout << "Collect all dots and power pellets to win." << endl;
    cout << "You have 3 lives. Press any key to return to the menu." << endl;
    _getch();
}

void playGame()
{
    resetGame();
    bool quitGame = false;

    while (lives > 0 && countDots() > 0 && !quitGame)
    {
        displayBoard();
        char key = _getch();

        if (key == 'x' || key == 'X')
            quitGame = true;
        else
            movePlayer(key);
    }

    displayBoard();
    cout << endl;

    if (countDots() == 0)
        cout << "YOU WIN! You collected every dot!" << endl;
    else if (lives == 0)
        cout << "GAME OVER! You ran out of lives." << endl;
    else
        cout << "You returned to the main menu." << endl;

    cout << "Final score: " << score << endl;
    cout << "Press any key to continue...";
    _getch();
}

int main()
{
    char choice;

    do
    {
        clearScreen();
        cout << "========== PAC-MAN GAME ==========" << endl << endl;
        cout << "1. Start Game" << endl;
        cout << "2. Instructions" << endl;
        cout << "3. Exit" << endl << endl;
        cout << "Enter your choice: ";
        choice = _getch();
        cout << choice << endl;

        if (choice == '1')
            playGame();
        else if (choice == '2')
            showInstructions();
        else if (choice == '3')
            cout << "Thanks for playing!" << endl;
        else
        {
            cout << "Invalid choice. Press any key...";
            _getch();
        }
    } while (choice != '3');

    return 0;
}