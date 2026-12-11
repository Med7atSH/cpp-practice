#include <iostream>
#include <string>
using namespace std;
class clsBoard
{
private:
    char _board[3][3];
    bool sameLine(int r1, int c1, int r2, int c2, int r3, int c3)
    {
        return (_board[r1][c1] != ' ')
            && _board[r1][c1] == _board[r2][c2]
            && _board[r1][c1] == _board[r3][c3];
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
        int row=(pos - 1) / 3;
        int col=(pos - 1) % 3;
        if (_board[row][col]==' ')
        {
            _board[row][col]=symbol;
            return true;
        }
        cout<<"\n this is the board pos :"<<_board[row][col]<<":"<<endl;
        return false;
    }
    bool isFull()
    {
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                if(_board[i][j] == ' ')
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
    string GetName()    {return _name;}
    char GetSymbol()    {return _symbol;}
};
class clsGame
{
private:
    clsPlayer _p1, _p2;
    clsBoard _board;
    bool isP1Turn=true;
public:
    clsGame(clsPlayer p1, clsPlayer p2) : _p1(p1), _p2(p2){}
    int AskMove()
    {
        _board.display();
        clsPlayer Player =(isP1Turn)? _p1:_p2;
        cout<<Player.GetName()<<endl;
        cout<<Player.GetSymbol()<<endl;
        cout<<"\nEnter The Postion To Mark : ";
        int pos;cin>>pos; 
        while (!_board.PlaceMark(pos,Player.GetSymbol()))
        {
            cout<<"\npls try agian this place already taken";
            cin>>pos; 
        }
        isP1Turn?isP1Turn=false:isP1Turn=true;
    }
    void Play()
    {
        while (!_board.isFull())
        {
            char winner = _board.CheckWinner();
            if (winner!=' ')
            {
                cout<<"EndGame \nWinner is :"<<winner<<endl;
                _board.display();
                return;
            }
            AskMove();
            _board.display();
        }
        cout<<"EndGame \nDraw :"<<endl;
    }
};

int main()
{

    clsPlayer player_X("Player 1", 'X');
    clsPlayer player_O("Player 2", 'O');
    clsGame Game(player_X, player_O);
    Game.Play();
}
