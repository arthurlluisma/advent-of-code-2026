#include <bits/stdc++.h>
using namespace std;
using ll = long long;

/*
longest is:
r -> v -> b -> g -> y -> o
*/

// roygbvroygbv
map<char, map<char, int>> dist = {
    {'r', {{'r', 6}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}}},
    {'o', {{'r', 5}, {'o', 6}, {'y', 1}, {'g', 2}, {'b', 3}, {'v', 4}}},
    {'y', {{'r', 4}, {'o', 5}, {'y', 6}, {'g', 1}, {'b', 2}, {'v', 3}}},
    {'g', {{'r', 3}, {'o', 4}, {'y', 5}, {'g', 6}, {'b', 1}, {'v', 2}}},
    {'b', {{'r', 2}, {'o', 3}, {'y', 4}, {'g', 5}, {'b', 6}, {'v', 1}}},
    {'v', {{'r', 1}, {'o', 2}, {'y', 3}, {'g', 4}, {'b', 5}, {'v', 6}}},
};

int main() {
    cin.tie(0)->sync_with_stdio(0);
    map<char, int> m;

    ifstream file("2.txt");
    if (!file) {
        cout << "Could not open input file" << "\n";
        return 0;
    }

    string s;
    if (!(file >> s)) {
        cout << "Could not read string" << "\n";
        return 0;
    }

    for (char c : s) {
        m[c]++;
    }

    string ns = "";
    for (int i = 0; i < m['r']; i++) {
        ns += "r";
    }
    for (int i = 0; i < m['v']; i++) {
        ns += "v";
    }
    for (int i = 0; i < m['b']; i++) {
        ns += "b";
    } 
    for (int i = 0; i < m['g']; i++) {
        ns += "g";
    }
    for (int i = 0; i < m['y']; i++) {
        ns += "y";
    }
    for (int i = 0; i < m['o']; i++) {
        ns += "o";
    } 

    ll ans = 0;
    char curr = 'r';
    for (char c : ns) {
        ans += dist[curr][c];
        curr = c;
    }

    cout << ans << "\n";

    return 0;
}