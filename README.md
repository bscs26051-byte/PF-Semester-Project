# Console Sudoku (C++)

A command-line Sudoku game written in C++. Load a puzzle from a text file, fill in the grid using simple commands, and get instant feedback on every move. The game tracks your move count and elapsed time and tells you when you've solved the puzzle.

## Features

- Loads puzzles from a plain text file
- Validates the puzzle on load (rejects bad characters, wrong line lengths, and clues that break Sudoku rules)
- Checks every move against row, column, and 3x3 box rules and explains why a move is invalid
- Clue cells are locked and cannot be changed or erased
- Player-entered numbers are marked with `*` so they stand out from the original clues
- Move counter and timer
- Automatic win detection

## Requirements

- A C++ compiler with C++11 support or later (g++, clang++, or MSVC)
- Windows is recommended, since the game uses `system("cls")` to clear the screen. On Linux/macOS, change it to `system("clear")`.

## Build and Run

```bash
g++ -std=c++11 -o sudoku main.cpp
./sudoku
```

On Windows with MSVC, open the project in Visual Studio and run it, or use the Developer Command Prompt:

```bat
cl /EHsc main.cpp
main.exe
```

When prompted, enter the name of your puzzle file (for example `puzzle.txt`).

## Puzzle File Format

The file must contain exactly **9 lines of 9 characters each**:

- `1`-`9` are given clues
- `.` is an empty cell

Example `puzzle.txt`:

```
53..7....
6..195...
.98....6.
8...6...3
4..8.3..1
7...2...6
.6....28.
...419..5
....8..79
```

## How to Play

The board is shown with row and column numbers from 1 to 9:

```
    1 2 3   4 5 6   7 8 9
  +-------+-------+-------+
1 | 5 3 . | . 7 . | . . . |
2 | 6 . . | 1 9 5 | . . . |
3 | . 9 8 | . . . | . 6 . |
  +-------+-------+-------+
  ...
```

- A number followed by a space is an original clue.
- A number followed by `*` is one you placed.
- `.` is an empty cell.

### Commands

| Command | Description | Example |
|---|---|---|
| `move <row> <col> <value>` | Place a number (1-9) in a cell. Use value `0` to erase. | `move 1 3 4` |
| `erase <row> <col>` | Clear a cell you filled in | `erase 1 3` |
| `check` | Show your move count and elapsed time | `check` |
| `quit` | Exit the game | `quit` |

### Error Messages

- `Row already has N`, `Column already has N`, `3x3 Box already has N`: the move breaks a Sudoku rule.
- `Cannot change a clue cell!`: clue cells are locked.
- `Unknown command!`: the command wasn't recognized.

## Code Overview

| Function | Purpose |
|---|---|
| `loadPuzzle` | Reads and validates the puzzle file, and marks clue cells |
| `printBoard` | Draws the grid in the console |
| `isValidMove` | Checks the row, column, and 3x3 box for a conflict and returns the reason |
| `isFinished` | Returns true when every cell is filled and valid |
| `main` | Game loop: reads commands, updates the board, tracks moves and time |

## Winning

When all 81 cells are filled with no rule violations, the game prints:

```
YOU WON! Moves: <count> | Time: <seconds>s
```

## Possible Improvements

- Hint and auto-solve commands
- Undo support
- Difficulty levels and a built-in puzzle generator
- Cross-platform screen clearing

## License

This project is open source. Add a license of your choice (for example MIT) before publishing.
