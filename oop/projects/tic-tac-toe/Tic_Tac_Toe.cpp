#include <iostream>
#include <string>
#include <limits>
#include <ctime>
#include <cstdlib>
using namespace std;
class clsBoard
{
private:
    char _board[3][3];
    bool sameLine(int r1, int c1, int r2, int c2, int r3, int c3)
    {
        return (_board[r1][c1] != ' ') && _board[r1][c1] == _board[r2][c2] && _board[r1][c1] == _board[r3][c3];
    }

public:
    clsBoard()
    {
        reset();
    }
    void reset()
    {
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                _board[i][j] = ' ';
            }
        }
    }
    void display()
    {
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                cout << " " << _board[i][j] << " ";
                j < 2 ? cout << "|" : cout << "";
            }
            i < 2 ? cout << "\n---+---+---\n" : cout << "";
        }
        cout << endl;
    }
    bool PlaceMark(int pos, char symbol)
    {
        if (pos < 1 || pos > 9)
        {
            return false;
        }

        int row = (pos - 1) / 3;
        int col = (pos - 1) % 3;
        if (_board[row][col] == ' ')
        {
            _board[row][col] = symbol;
            return true;
        }
        return false;
    }
    bool isFull()
    {
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                if (_board[i][j] == ' ')
                    return false;
            }
        }
        return true;
    }
    char CheckWinner()
    {
        for (int i = 0; i < 3; i++)
        {
            if (sameLine(i, 0, i, 1, i, 2))
                return _board[i][0];
            if (sameLine(0, i, 1, i, 2, i))
                return _board[0][i];
        }
        if (sameLine(0, 0, 1, 1, 2, 2))
            return _board[0][0];
        if (sameLine(2, 0, 1, 1, 0, 2))
            return _board[2][0];
        return ' ';
    }
};
class clsPlayer
{
private:
    string _name;
    char _symbol;

public:
    clsPlayer(string name, char symbol)
    {
        _name = name;
        _symbol = symbol;
    }
    virtual ~clsPlayer() {}
    string GetName() { return _name; }
    char GetSymbol() { return _symbol; }
    virtual int ChooseMove(clsBoard &board) = 0;
};
class clsHumanPlayer : public clsPlayer
{
private:
public:
    clsHumanPlayer(string name, char symbol) : clsPlayer(name, symbol)
    {
    }
    int ChooseMove(clsBoard &board) override
    {
        cout << GetName() << endl;
        int pos;
        cout << "\nEnter the position to mark:";
        while (!(cin >> pos))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nInvalid position , pls try again: ";
        }
        return pos;
    }
};
class clsComputerPlayer : public clsPlayer
{

public:
    clsComputerPlayer(string name, char symbol) : clsPlayer(name, symbol)
    {
    }
    int ChooseMove(clsBoard &board) override
    {
        int pos;
        pos = rand() % 9 + 1;
        return pos;
    }
};
class clsGame
{
private:
    clsBoard _board;
    bool isP1Turn = true;
    int _mode;
    clsPlayer *_p1, *_p2;

    string _lastMove = "";

    void ClearBoard()
    {
        system("cls");
        _board.display();
        cout << _lastMove << endl;
    }

public:
    clsGame()
    {
        _mode = chooseMode();
        _p1 = new clsHumanPlayer("Player 1", 'X');
        if (_mode == 1)
        {
            _p2 = new clsHumanPlayer("Player 2", 'O');
        }
        else
        {
            _p2 = new clsComputerPlayer("Computer", 'O');
        }
    }
    ~clsGame()
    {
        delete _p1;
        delete _p2;
    }
    int chooseMode()
    {
        cout << "choose game mode pls" << endl;
        cout << "Human             :1" << endl;
        cout << "Computer          :2" << endl;
        int mode;
        while (!(cin >> mode) || (mode != 1 && mode != 2))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nInvalid position , pls enter 1 or 2 : ";
        }
        return mode;
    }

    void AskMove()
    {
        clsPlayer *Player = (isP1Turn) ? _p1 : _p2;
        int pos = Player->ChooseMove(_board);
        while (!_board.PlaceMark(pos, Player->GetSymbol()))
        {
            if (Player->GetName() != "Computer")
                cout << "\nInvalid position or already taken, try again.\n";
            pos = Player->ChooseMove(_board);
        }
        _lastMove = Player->GetName() + " played at " + to_string(pos);
        isP1Turn ? isP1Turn = false : isP1Turn = true;
    }

    void Play()
    {

        while (!_board.isFull())
        {
            ClearBoard();
            AskMove();
            char winner = _board.CheckWinner();
            if (winner != ' ')
            {
                ClearBoard();
                clsPlayer *w = (_p1->GetSymbol() == winner) ? _p1 : _p2;
                cout << "\n"
                     << w->GetName() << " (" << winner << ") wins!" << endl;
                return;
            }
        }
        ClearBoard();
        cout << "EndGame \nDraw" << endl;
    }
};

int main()
{
    srand(time(0));
    clsGame game;
    game.Play();
}
