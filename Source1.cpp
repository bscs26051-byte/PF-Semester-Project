#include <iostream>
using namespace std;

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
                // validation function required here only structure is presented. Hasseb Bhai ab aap Upload kro apna function
                cout << "Error on line " << (r + 1) << ": " << reason << "\n";
                return false;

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
}
