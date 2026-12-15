// Online C++ compiler (editor)
// Write and run C++ online using this editor.

#include <bits/stdc++.h>
using namespace std;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    string s = "";
    string curr;
    while (getline(cin, curr)) {
        s += curr;
    }

    map<char, vector<int>> m;
    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] != '?') m[s[i]].push_back(i);
    }
    
    bool correct = true;
    int ans = -1;
    vector<char> v(20001);
    for (int i = 1; i <= (int)s.size(); i++) {
        for (auto it = m.begin(); it != m.end(); it++) {
            for (int idx : it->second) {
                if (v[idx % i] != '\0' && v[idx % i] != it->first) {
                    correct = false;
                    break;
                }
                v[idx % i] = it->first;
            }

            if (!correct) break;
        }

        if (correct) {
            cout << "ans: " << i << "\n";
            return 0;
        }
        
        correct = true;
        for (int j = 0; j < 20000; j++) {
            v[j] = '\0';
        }
    }
    
    
    return 0;
}
