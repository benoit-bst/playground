/*
 * Goal: Practice forward/reverse loops, pair enumeration, and matrix traversals.
 * Example: For {A, B, C}, distinct index pairs i < j are (A,B), (A,C), (B,C).
 *
 * Compile (GCC, from this directory): g++ -std=c++20 basic_loop.cc -o /tmp/basic_loop
 * Run: /tmp/basic_loop
 */
#include <bits/stdc++.h>

using namespace std;

void backtracking(const vector<vector<size_t>>& matrix, vector<vector<bool>>& checked, int x, int y) {

    if (x < 0 || y < 0 || x >= ssize(matrix) || y >= ssize(matrix[x]) || checked[x][y])
        return;

    cout << matrix[x][y] << " ";
    checked[x][y] = true;

    backtracking(matrix, checked, x + 1, y);
    backtracking(matrix, checked, x, y + 1);
    backtracking(matrix, checked, x - 1, y);
    backtracking(matrix, checked, x, y - 1);
};

int main()
{
    vector<string> in = {"A", "B", "C", "D", "E", "F"};
    const auto n = ssize(in);

    {
        /*
         * O(N)
         *
         * F,E,D,C,B,A
         */
        cout << "-----------------" << endl;
        for (const auto& value : in | views::reverse) {
            cout << value << " ";
        }
        cout << endl;
    }
    {
        /*
         * O(N^2)
         *
         * A,B A,C A,D A,E A,F
         * B,C B,D B,E B,F
         * C,D C,E C,F
         * D,E D,F
         * E,F
         */
        cout << "-----------------" << endl;
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                cout << in[i] << "," << in[j] << " ";
            }
            cout << endl;
        }
    }
    {
        /*
         * O(N^2)
         *
         * A,F A,E A,D A,C A,B
         * B,F B,E B,D B,C
         * C,F C,E C,D
         * D,F D,E
         * E,F
         */
        cout << "-----------------" << endl;
        for (int i = 0; i < n; ++i) {
            for (int j = n - 1; j >= i + 1; --j) {
                cout << in[i] << "," << in[j] << " ";
            }
            cout << endl;
        }
    }
    {
        /*
         * O(N^2)
         *
         * E,F
         * D,F D,E
         * C,F C,E C,D
         * B,F B,E B,D B,C
         * A,F A,E A,D A,C A,B
         */
        cout << "-----------------" << endl;
        for (int i = n - 1; i >= 0; --i) {
            for (int j = n - 1; j >= i + 1; --j) {
                cout << in[i] << "," << in[j] << " ";
            }
            cout << endl;
        }
    }
    {
        /*
         * O(N^2)
         *
         * A,A A,B A,C A,D A,E A,F
         * B,A B,B B,C B,D B,E B,F
         * C,A C,B C,C C,D C,E C,F
         * D,A D,B D,C D,D D,E D,F
         * E,A E,B E,C E,D E,E E,F
         * F,A F,B F,C F,D F,E F,F
         */
        cout << "-----------------" << endl;
        for (const auto& first : in) {
            for (const auto& second : in) {
                cout << first << "," << second << " ";
            }
            cout << endl;
        }
    }
    vector< vector<size_t> > matrix {
        { 1, 2, 3, 4, 5, 6, 7, 8, 9 },
        { 1, 2, 3, 4, 5, 6, 7, 8, 9 },
        { 1, 2, 3, 4, 5, 6, 7, 8, 9 },
        { 1, 2, 3, 4, 5, 6, 7, 8, 9 },
        { 1, 2, 3, 4, 5, 6, 7, 8, 9 },
        { 1, 2, 3, 4, 5, 6, 7, 8, 9 },
        { 1, 2, 3, 4, 5, 6, 7, 8, 9 },
        { 1, 2, 3, 4, 5, 6, 7, 8, 9 },
        { 1, 2, 3, 4, 5, 6, 7, 8, 9 }
    };
    const auto row = matrix.size();
    {
        /*
         * O(N^2)
         *
         * 1 2 3 4 5 6 7 8 9
         * 1 2 3 4 5 6 7 8 9
         * 1 2 3 4 5 6 7 8 9
         * 1 2 3 4 5 6 7 8 9
         * 1 2 3 4 5 6 7 8 9
         * 1 2 3 4 5 6 7 8 9
         * 1 2 3 4 5 6 7 8 9
         * 1 2 3 4 5 6 7 8 9
         * 1 2 3 4 5 6 7 8 9
         *
         */
        cout << "-----------------" << endl;
        // row
        for (const auto& values : matrix) {
            for (const auto value : values) {
                cout << value << " ";
            }
            cout << endl;
        }
    }
    {
        /*
         * O(N^2)
         *
         * 1 2 3 4 5 6 7 8 9
         *   2 3 4 5 6 7 8 9
         *     3 4 5 6 7 8 9
         *       4 5 6 7 8 9
         *         5 6 7 8 9
         *           6 7 8 9
         *             7 8 9
         *               8 9
         *                 9
         *
         */
        cout << "-----------------" << endl;
        // row
        for (size_t x = 0; x < row; ++x) {
            // col
            for (const auto value : matrix[x] | views::drop(x)) {
                cout << value << " ";
            }
            cout << endl;
        }
    }
    {
        /*
         * O(N^2)
         *
         * 1
         * 1 2
         * 1 2 3
         * 1 2 3 4
         * 1 2 3 4 5
         * 1 2 3 4 5 6
         * 1 2 3 4 5 6 7
         * 1 2 3 4 5 6 7 8
         * 1 2 3 4 5 6 7 8 9
         *
         */
        cout << "-----------------" << endl;
        // row
        for (size_t x = 0; x < row; ++x) {
            // col
            for (const auto value : matrix[x] | views::take(x + 1)) {
                cout << value << " ";
            }
            cout << endl;
        }
    }
    {
        constexpr size_t N = 3; //sub matrix size
        int start_index_x = 0;
        int start_index_y = 0;
        /*
         * O(N^2)
         *
         * 1 2 3
         * 1 2 3
         * 1 2 3
         */
        cout << "-----------------" << endl;
        // row
        for (size_t x = 0; x < N; ++x) {
            // col
            for (size_t y = 0; y < N; ++y) {
                cout << matrix[start_index_x + x][start_index_y + (y % N)] << " ";
            }
            cout << endl;
        }
    }
    {
        /*
         * O(N^2)
         *
         * flood recursion
         */
        cout << "-----------------" << endl;
        vector<vector<bool>> checked;
        checked.reserve(matrix.size());
        for (const auto& values : matrix)
            checked.emplace_back(values.size(), false);

        backtracking(matrix, checked, 0, 0);
        cout << endl;
    }


    {
        /*
         * O(N)
         *
         * diagonal
         *
         * 1 2 3 4 5 6 7 8 9
         * 1 2 3 4 5 6 7 8 9
         * 1 2 3 4 5 6 7 8 9
         * 1 2 3 4 5 6 7 8 9
         * 1 2 3 4 5 6 7 8 9
         * 1 2 3 4 5 6 7 8 9
         * 1 2 3 4 5 6 7 8 9
         * 1 2 3 4 5 6 7 8 9
         * 1 2 3 4 5 6 7 8 9
         *
         * 3 2 1
         * 3 2 1
         * 3 4 5
         * 3 4 5 6 7 8 9
         */
        cout << "-----------------" << endl;
        int start_x = 2;
        int start_y = 2;
        /* Check upper diagonal on left side */
        for (int i = start_x, j = start_y; i >= 0 && j >= 0; i--, j--)
            cout << matrix[i][j]<< " ";
        cout << endl;

        /* Check lower diagonal on left side */
        for (int i = start_x, j = start_y; i < ssize(matrix) && j >= 0; i++, j--)
            cout << matrix[i][j]<< " ";
        cout << endl;

        /* Check upper diagonal on right side */
        for (int i = start_x, j = start_y; j < ssize(matrix) && i >= 0; i--, j++)
            cout << matrix[i][j]<< " ";
        cout << endl;

        /* Check lower diagonal on right side */
        for (int i = start_x, j = start_y; j < ssize(matrix) && i < ssize(matrix); i++, j++)
            cout << matrix[i][j]<< " ";
        cout << endl;

    }

    return 0;
}

