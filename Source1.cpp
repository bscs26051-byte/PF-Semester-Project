#include <iostream>
#include <ctime>
#include <fstream>
#include <string>
using namespace std;

void printBoard(int board[9][9], bool isClue[9][9]) {
    cout << "    1 2 3   4 5 6   7 8 9\n";
    cout << "  +-------+-------+-------+\n";
    for (int r = 0; r < 9; r++) {
        cout << r + 1 << " | ";
        for (int c = 0; c < 9; c++) {
            if (board[r][c] == 0)
                cout << ". ";
            else if (isClue[r][c])
                cout << board[r][c] << " ";
            else
                cout << board[r][c] << "*";
            if ((c + 1) % 3 == 0) cout << "| ";
        }
        cout << "\n";
        if ((r + 1) % 3 == 0) cout << "  +-------+-------+-------+\n";
    }
}

bool isValidMove(int board[9][9], int r, int c, int val, string& reason)
{
    for (int i = 0; i < 9; i++) {
        if (i != c && board[r][i] == val) {
            reason = "Row already has " + to_string(val);
            return false;
        }
        if (i != r && board[i][c] == val) {
            reason = "Column already has " + to_string(val);
            return false;
        }
        int boxR = 3 * (r / 3) + i / 3;
        int boxC = 3 * (c / 3) + i % 3;
        if ((boxR != r || boxC != c) && board[boxR][boxC] == val) {
            reason = "3x3 Box already has " + to_string(val);
            return false;
        }
    }
    return true;
}

bool loadPuzzle(string filename, int board[][9], bool isClue[][9]) {
    ifstream rdr(filename);
    if (!rdr) {
        cout << "Error: Could not open file '" << filename << "'." << endl;
        return false;
    }

    string line, reason;
    int r = 0;

    while (getline(rdr, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (r >= 9 || line.length() != 9) {
            cout << "Error on line " << (r + 1) << ": Must be 9 lines of 9 chars.\n";
            return false;
        }

        for (int c = 0; c < 9; c++) {
            char ch = line[c];
            if (ch == '.') {
                board[r][c] = 0;
                isClue[r][c] = false;
            }
            else if (ch >= '1' && ch <= '9') {
                int val = ch - '0';
                if (!isValidMove(board, r, c, val, reason)) 
                {
                    cout << "Error on line " << (r + 1) << ": " << reason << "\n";
                    return false;
                }
                board[r][c] = val;
                isClue[r][c] = true;
            }
            else {
                cout << "Error on line " << (r + 1) << ": Invalid character '" << ch
                    << "'\n";
                return false;
            }
        }
        r++;
    }

    if (r != 9) {
        cout << "Error: File has " << r << " lines (expected 9).\n";
        return false;
    }
    return true;
}


int main()
{
    int board[9][9] = { 0 };
    bool isClue[9][9] = { false };
    int moveCount = 0;
    string filename;

    cout << "Enter name of the input file: ";
    cin >> filename;
    if (!loadPuzzle(filename, board, isClue)) {
        return -1;
    }
    time_t startTime = time(0);
    string status = "Game started!";
    string cmd;


    while (true) {
        system("cls");
        printBoard(board, isClue);
    }

}
