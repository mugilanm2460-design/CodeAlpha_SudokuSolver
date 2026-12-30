#include <iostream>
using namespace std;

bool isSafe(int g[9][9], int row, int col, int num) {
    for (int i = 0; i < 9; i++)
        if (g[row][i] == num || g[i][col] == num) return false;
    int r = row - row % 3, c = col - col % 3;
    for (int i = r; i < r + 3; i++)
        for (int j = c; j < c + 3; j++)
            if (g[i][j] == num) return false;
    return true;
}

bool solve(int g[9][9]) {
    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {
            if (g[row][col] != 0) continue;
            for (int num = 1; num <= 9; num++) {
                if (isSafe(g, row, col, num)) {
                    g[row][col] = num;
                    if (solve(g)) return true;
                    g[row][col] = 0;  // backtrack
                }
            }
            return false;
        }
    }
    return true;
}

int main() {
    int g[9][9];
    cout << "Enter 9 rows of 9 numbers (0 = empty), separated by spaces:\n";
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (!(cin >> g[i][j]) || g[i][j] < 0 || g[i][j] > 9) {
                cout << "Invalid input.\n";
                return 1;
            }
        }
    }

    // Check that the given numbers do not break the rules
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            int num = g[i][j];
            if (num == 0) continue;
            g[i][j] = 0;
            bool ok = isSafe(g, i, j, num);
            g[i][j] = num;
            if (!ok) {
                cout << "Invalid puzzle: repeated number.\n";
                return 1;
            }
        }
    }

    if (!solve(g)) {
        cout << "No solution exists.\n";
        return 0;
    }
    cout << "\nSolved:\n";
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) cout << g[i][j] << ' ';
        cout << '\n';
    }
    return 0;
}
