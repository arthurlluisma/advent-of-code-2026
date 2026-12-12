#include <bits/stdc++.h>
using namespace std;
using ll = long long;

/*
Idea:
- For each row:
    - For each column:
        - Loop through lengths:
            - Loop through possible transformations
            - Check if all 4 are #
            - Increment square count by 1

Possible transformations:
- For each coord: # Iteratively shift until you repeat the original coord
    - Shift top left 1 RIGHT
    - Shift top right 1 DOWN
    - Shift bot left 1 UP
    - Shift bot right 1 LEFT

Edge cases
- Current transformation is same as first
    - Do not double count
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

                currR++, currC++;

                if (
                    grid[i][j] == '#' &&
                    grid[i][currC] == '#' &&
                    grid[currR][j] == '#' &&
                    grid[currR][currC] == '#'
                ) ans++;

                pair<int, int> topLeft = {i, j};
                pair<int, int> topRight = {i, currC};
                pair<int, int> botLeft = {currR, j};
                pair<int, int> botRight = {currR, currC};
                while (true) {
                    topLeft.second++;
                    topRight.first++;
                    botLeft.first--;
                    botRight.second--;

                    if (i == botLeft.first) break;

                    if (!(
                        valid(topLeft.first, topLeft.second) &&
                        valid(topRight.first, topRight.second) &&
                        valid(botLeft.first, botLeft.second) &&
                        valid(botRight.first, botRight.second)
                    )) break;

                    if (
                        grid[topLeft.first][topLeft.second] == '#' &&
                        grid[topRight.first][topRight.second] == '#' &&
                        grid[botLeft.first][botLeft.second] == '#' &&
                        grid[botRight.first][botRight.second] == '#'
                    ) ans++;
                }
            }
        }
    }

    cout << ans << "\n";

    return 0;
}