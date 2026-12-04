#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

char board[3][3] = {{'1', '2', '3'},
                    {'4', '5', '6'},
                    {'7', '8', '9'}};
int moveCount = 0;

bool markPlayer(char cellChoice, char player)
{
    if (cellChoice == 'X' || cellChoice == 'O' || cellChoice == 'x' || cellChoice == 'o')
    {
        return false;
    }

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] == cellChoice)
            {
                board[i][j] = player;
                return true;
            }
        }
    }
    return false;
}

void printBoard()
{
    cout << "--------------\n";
    for (int i = 0; i < 3; i++)
    {
        cout << " |";
        for (int j = 0; j < 3; j++)
        {
            cout << " " << board[i][j] << " ";
        }
        cout << " |";
        cout << endl;
    }
    cout << "--------------\n";
}

bool sameLine(int r1, int c1, int r2, int c2, int r3, int c3)
{
    return board[r1][c1] == board[r2][c2] && board[r1][c1] == board[r3][c3];
}

char getWinner()
{
    for (int i = 0; i < 3; i++)
    {
        if (sameLine(i, 0, i, 1, i, 2))
            return board[i][0];
        if (sameLine(0, i, 1, i, 2, i))
            return board[0][i];
    }
    if (sameLine(0, 0, 1, 1, 2, 2))
        return board[0][0];
    if (sameLine(2, 0, 1, 1, 0, 2))
        return board[2][0];
    return ' ';
}

char playerTurn(int &turnIndex)
{
    if (turnIndex % 2 != 0)
    {
        turnIndex++;
        return 'X';
    }
    else
    {
        turnIndex++;
        return 'O';
    }
}

void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

char getPlayerChoice(char player)
{
    cout << "player " << player << " to go :";
    string input;
    if (!(cin >> input))
        exit(0);
    return input.size() == 1 ? input[0] : '0';
}

int main()
{
    int turnIndex = 5;
    string message;
    while (moveCount < 9)
    {
        clearScreen();
        printBoard();
        if (!message.empty())
        {
            cout << message << endl;
            message.clear();
        }

        char player = playerTurn(turnIndex);
        char cellChoice = getPlayerChoice(player);

        if (markPlayer(cellChoice, player))
        {
            moveCount++;
            char winner = getWinner();
            if (winner != ' ')
            {
                clearScreen();
                printBoard();
                cout << "player " << winner << " is the winner ";
                cout << "\n The end ";
                return 0;
            }
        }
        else
        {
            turnIndex--;
            message = "Invalid choice, please pick a free cell from 1 to 9";
        }
    }
    clearScreen();
    printBoard();
    cout << "draw";
}
