#include <bits/stdc++.h>
using namespace std;
using ll = long long;

/*
Idea:
- For each row:
    - For each column:
        - Loop through (c+1), (r+1), (r+1 && c+1)
        - Check if all 4 are #
        - Increment square count by 1
*/

int sz;

bool valid(int r, int c) {
    return r >= 0 && r < sz && c >= 0 && c < sz;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    vector<vector<char>> grid;

    ifstream file("3.txt");
    if (!file) {
        cout << "Could not open input file" << "\n";
        return 0;
    }

    string s;
    while (file >> s) {
        vector<char> v = {};
        for (char c : s) {
            v.push_back(c);
        }
        grid.push_back(v);
    }

    sz = (int)grid.size();

    ll ans = 0;
    for (int i = 0; i < (int)grid.size(); i++) {
        for (int j = 0; j < (int)grid[i].size(); j++) {
            int currR = i, currC = j;
            while (true) {
                if (!(valid(i, currC+1) && valid(currR+1, j) && valid(currR+1, currC+1))) break;

                if (
                    grid[i][j] == '#' &&
                    grid[i][currC+1] == '#' &&
                    grid[currR+1][j] == '#' &&
                    grid[currR+1][currC+1] == '#'
                ) ans++;

                currR++, currC++;
            }
        }
    }

    cout << ans << "\n";

    return 0;
}