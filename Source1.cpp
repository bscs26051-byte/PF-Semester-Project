#include <iostream>
#include <ctime>
#include <fstream>
#include <string>
#include <cstdlib>
using namespace std;

bool isValidMove(int board[9][9], int r, int c, int val, string &reason);

void menu()
{
    cout << "Commands: move r c v | erase r c | check | hint | cands r c | solve | generate level | quit\n";
}

bool isFinished(int board[9][9])
{
    string reason;
    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            if (board[r][c] == 0 || !isValidMove(board, r, c, board[r][c], reason))
                return false;
        }
    }
    return true;
}

void printBoard(int board[9][9], bool isClue[9][9])
{
    cout << "    1 2 3   4 5 6   7 8 9\n";
    cout << "  +-------+-------+-------+\n";
    for (int r = 0; r < 9; r++)
    {
        cout << r + 1 << " | ";
        for (int c = 0; c < 9; c++)
        {
            if (board[r][c] == 0)
                cout << ". ";
            else if (isClue[r][c])
                cout << board[r][c] << " ";
            else
                cout << board[r][c] << "*";
            if ((c + 1) % 3 == 0)
                cout << "| ";
        }
        cout << "\n";
        if ((r + 1) % 3 == 0)
            cout << "  +-------+-------+-------+\n";
    }
}

bool loadPuzzle(string filename, int board[][9], bool isClue[][9])
{
    ifstream rdr(filename);
    if (!rdr)
    {
        cout << "Error: Could not open file '" << filename << "'." << endl;
        return false;
    }

    string line, reason;
    int r = 0;

    while (getline(rdr, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (r >= 9 || line.length() != 9)
        {
            cout << "Error on line " << (r + 1) << ": Must be 9 lines of 9 chars.\n";
            return false;
        }

        for (int c = 0; c < 9; c++)
        {
            char ch = line[c];
            if (ch == '.')
            {
                board[r][c] = 0;
                isClue[r][c] = false;
            }
            else if (ch >= '1' && ch <= '9')
            {
                int val = ch - '0';
                if (!isValidMove(board, r, c, val, reason))
                {
                    cout << "Error on line " << (r + 1) << ": " << reason << "\n";
                    return false;
                }
                board[r][c] = val;
                isClue[r][c] = true;
            }
            else
            {
                cout << "Error on line " << (r + 1) << ": Invalid character '" << ch
                     << "'\n";
                return false;
            }
        }
        r++;
    }

    if (r != 9)
    {
        cout << "Error: File has " << r << " lines (expected 9).\n";
        return false;
    }
    return true;
}

bool isValidMove(int board[9][9], int r, int c, int val, string &reason)
{
    for (int i = 0; i < 9; i++)
    {
        if (i != c && board[r][i] == val)
        {
            reason = "Row already has " + to_string(val);
            return false;
        }
        if (i != r && board[i][c] == val)
        {
            reason = "Column already has " + to_string(val);
            return false;
        }
        int boxR = 3 * (r / 3) + i / 3;
        int boxC = 3 * (c / 3) + i % 3;
        if ((boxR != r || boxC != c) && board[boxR][boxC] == val)
        {
            reason = "3x3 Box already has " + to_string(val);
            return false;
        }
    }
    return true;
}

bool solve(int board[9][9], long long &calls)
{
    calls++;
    string reason;
    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            if (board[r][c] == 0)
            {
                for (int v = 1; v <= 9; v++)
                {
                    if (isValidMove(board, r, c, v, reason))
                    {
                        board[r][c] = v;
                        if (solve(board, calls))
                            return true;
                        board[r][c] = 0;
                    }
                }
                return false;
            }
        }
    }
    return true;
}

void solvePuzzle(int board[9][9], bool isClue[9][9])
{
    int solved[9][9] = {0};
    for (int r = 0; r < 9; r++)
        for (int c = 0; c < 9; c++)
            if (isClue[r][c])
                solved[r][c] = board[r][c];

    long long calls = 0;
    clock_t start = clock();
    bool found = solve(solved, calls);
    double ms = (clock() - start) * 1000.0 / CLOCKS_PER_SEC;

    if (found)
        printBoard(solved, isClue);
    else
        cout << "No solution.\n";
    cout << "Recursive calls: " << calls << " | Time: " << ms << " ms\n";
}

int getCandidates(int board[9][9], int r, int c, string &list)
{
    int count = 0;
    string reason;
    list = "";
    if (board[r][c] != 0)
        return 0; 
    for (int v = 1; v <= 9; v++)
    {
        if (isValidMove(board, r, c, v, reason))
        {
            list += to_string(v) + " ";
            count++;
        }
    }
    return count;
}

string getHint(int board[9][9])
{
    int solved[9][9];
    for (int r = 0; r < 9; r++)
        for (int c = 0; c < 9; c++)
            solved[r][c] = board[r][c];

    long long calls = 0;
    if (!solve(solved, calls))
        return "No solution from here. Erase a wrong entry, or the puzzle is impossible.";

    string list;
    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            if (getCandidates(board, r, c, list) == 1)
            {
                return "Hint: (" + to_string(r + 1) + "," + to_string(c + 1) + ") must be " + list +
                       "- all other digits are already in its row, column or box.";
            }
        }
    }

    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            if (board[r][c] == 0)
            {
                return "Hint (from solver): put " + to_string(solved[r][c]) + " at (" +
                       to_string(r + 1) + "," + to_string(c + 1) + ").";
            }
        }
    }
    return "The board is already full.";
}

void countSolutions(int board[9][9], int &count)
{
    string reason;
    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            if (board[r][c] == 0)
            {
                for (int v = 1; v <= 9; v++)
                {
                    if (isValidMove(board, r, c, v, reason))
                    {
                        board[r][c] = v;
                        countSolutions(board, count);
                        board[r][c] = 0;
                        if (count >= 2)
                            return; 
                    }
                }
                return;
            }
        }
    }
    count++; 
}

bool fillRandom(int board[9][9])
{
    string reason;
    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            if (board[r][c] == 0)
            {
                int digits[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
                for (int i = 8; i > 0; i--)
                { 
                    int j = rand() % (i + 1);
                    int tmp = digits[i];
                    digits[i] = digits[j];
                    digits[j] = tmp;
                }
                for (int i = 0; i < 9; i++)
                {
                    if (isValidMove(board, r, c, digits[i], reason))
                    {
                        board[r][c] = digits[i];
                        if (fillRandom(board))
                            return true;
                        board[r][c] = 0;
                    }
                }
                return false;
            }
        }
    }
    return true;
}

int generatePuzzle(int board[9][9], bool isClue[9][9], int targetClues)
{
    for (int r = 0; r < 9; r++)
        for (int c = 0; c < 9; c++)
            board[r][c] = 0;
    fillRandom(board);

    int order[81];
    for (int i = 0; i < 81; i++)
        order[i] = i;
    for (int i = 80; i > 0; i--)
    {
        int j = rand() % (i + 1);
        int tmp = order[i];
        order[i] = order[j];
        order[j] = tmp;
    }

    int clues = 81;
    for (int k = 0; k < 81 && clues > targetClues; k++)
    {
        int r = order[k] / 9;
        int c = order[k] % 9;
        int saved = board[r][c];
        board[r][c] = 0;

        int temp[9][9];
        for (int i = 0; i < 9; i++)
            for (int j = 0; j < 9; j++)
                temp[i][j] = board[i][j];
        int count = 0;
        countSolutions(temp, count);

        if (count != 1)
            board[r][c] = saved;
        else
            clues--;
    }

    for (int r = 0; r < 9; r++)
        for (int c = 0; c < 9; c++)
            isClue[r][c] = (board[r][c] != 0);
    return clues;
}

int main()
{
    srand((unsigned)time(0));

    int board[9][9] = {0};
    bool isClue[9][9] = {false};
    int moveCount = 0;
    string filename;

    cout << "Enter name of the input file: ";
    cin >> filename;
    if (!loadPuzzle(filename, board, isClue))
    {
        return -1;
    }
    time_t startTime = time(0);
    string status = "Game started!";
    string cmd;

    while (true)
    {
        system("cls");
        printBoard(board, isClue);
        menu();

        if (isFinished(board))
        {
            cout << "\nYOU WON! Moves: " << moveCount
                 << " | Time: " << (time(0) - startTime) << "s\n";
            break;
        }

        cout << "Status: " << status << "\n";
        cout << "Enter command: ";
        if (!(cin >> cmd))
            break;

        if (cmd == "move")
        {
            int r, c, v;
            if (!(cin >> r >> c >> v))
            {
                status = "Error: use move r c v with numbers.";
            }
            else if (r < 1 || r > 9 || c < 1 || c > 9 || v < 0 || v > 9)
            {
                status = "Error: Row, col, and value must be 1-9 (0 to erase).";
            }
            else if (isClue[r - 1][c - 1])
            {
                status = "Error: Cannot change a clue cell!";
            }
            else if (v == 0)
            {
                board[r - 1][c - 1] = 0;
                moveCount++;
                status = "Erased (" + to_string(r) + "," + to_string(c) + ")";
            }
            else
            {
                string reason;
                if (isValidMove(board, r - 1, c - 1, v, reason))
                {
                    board[r - 1][c - 1] = v;
                    moveCount++;
                    status = "Placed " + to_string(v) + " at (" + to_string(r) + "," +
                             to_string(c) + ")";
                }
                else
                {
                    status = "Invalid: " + reason;
                }
            }
        }
        else if (cmd == "erase")
        {
            int r, c;
            if (!(cin >> r >> c))
            {
                status = "Error: use erase r c with numbers.";
            }
            else if (r < 1 || r > 9 || c < 1 || c > 9)
            {
                status = "Error: Row and col must be 1-9.";
            }
            else if (isClue[r - 1][c - 1])
            {
                status = "Error: Cannot erase a clue cell!";
            }
            else
            {
                board[r - 1][c - 1] = 0;
                moveCount++;
                status = "Erased (" + to_string(r) + "," + to_string(c) + ")";
            }
        }
        else if (cmd == "check")
        {
            status = "Moves: " + to_string(moveCount) +
                     " | Time: " + to_string(time(0) - startTime) + "s";
        }
        else if (cmd == "solve")
        {
            solvePuzzle(board, isClue);
            cin.ignore(1000, '\n');
            cout << "Press Enter to continue...";
            status = "Back to your game.";
        }
        else if (cmd == "hint")
        {
            status = getHint(board);
        }
        else if (cmd == "cands")
        {
            int r, c;
            string list;
            if (!(cin >> r >> c) || r < 1 || r > 9 || c < 1 || c > 9)
            {
                status = "Error: use cands r c with numbers 1-9.";
            }
            else if (board[r - 1][c - 1] != 0)
            {
                status = "That cell is already filled.";
            }
            else if (getCandidates(board, r - 1, c - 1, list) == 0)
            {
                status = "No possible values. An earlier entry is wrong.";
            }
            else
            {
                status = "Possible values: " + list;
            }
        }
        else if (cmd == "generate")
        {
            string level;
            int target = 0;
            cin >> level;
            if (level == "easy")
                target = 40;
            else if (level == "medium")
                target = 32;
            else if (level == "hard")
                target = 26;

            if (target == 0)
            {
                status = "Error: use generate easy, medium or hard.";
            }
            else
            {
                int clues = generatePuzzle(board, isClue, target);
                moveCount = 0;
                startTime = time(0);
                status = "New " + level + " puzzle generated with " + to_string(clues) + " clues.";
            }
        }
        else if (cmd == "quit")
        {
            break;
        }
        else
        {
            status = "Unknown command!";
        }

        cin.clear();
        cin.ignore(1000, '\n');
    }

    return 0;
}
