# Tic-Tac-Toe (Console, C++)

OOP course project: a console X-O game on a 3x3 board.

## Features
- Two modes: Player vs Player, and Player vs Computer (random moves)
- Move validation (out of range, taken cell, non-numeric input)
- Win and draw detection

## OOP concepts used
- **Encapsulation:** the board is modified only through validated methods (`PlaceMark`)
- **Inheritance and polymorphism:** `clsPlayer` is abstract, with `clsHumanPlayer` and `clsComputerPlayer` overriding `ChooseMove`

## Classes
| Class | Responsibility |
|---|---|
| `clsBoard` | 3x3 grid, placing marks, winner and full-board checks |
| `clsPlayer` (abstract) | name, symbol, and `ChooseMove(board)` |
| `clsHumanPlayer` | reads the move from the keyboard |
| `clsComputerPlayer` | picks a random position |
| `clsGame` | game loop, turns, and mode selection |

## Run
Windows only (uses `system("cls")`).
