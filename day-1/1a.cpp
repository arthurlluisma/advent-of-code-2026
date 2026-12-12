#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    cin.tie(0)->sync_with_stdio(0);
    map<int, int> m;

    ifstream file("1.txt");
    if (!file) {
        cout << "Could not open input file" << "\n";
        return 0;
    }

    int n;
    while (file >> n) {
        m[n]++;
    }

    map<int, vector<int>> rm;
    for (auto it = m.begin(); it != m.end(); it++) {
        rm[it->second].push_back(it->first);
    }

    vector<int> nums = {};
    for (auto it = prev(rm.end()); it != prev(rm.begin()); it--) {
        if ((int)nums.size() == 3) break;
        for (int i : it->second) {
            nums.push_back(i);
            if ((int)nums.size() == 3) break;
        }
    }

    ll ans = nums[0] * nums[1] * nums[2];
    cout << ans << "\n";

    return 0;
}