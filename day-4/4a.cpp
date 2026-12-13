#include <bits/stdc++.h>
using namespace std;
using ll = long long;

/*
Problem:
- Figure out the fewest number of instructions required to reprint each barcode in the list

Brute-Force: O((8 * 6^8) * 4022) -> DOABLE IF YOU WAIT ~10 MINUTES
- For each string:
    - For each length (1 -> len(barcode)):
        - Try all permutations of possible strings

Insights:
- If zero or one color exists, you can just use one instruction (one color)
- Maximum ans for each barcode is len(barcode)
*/

bool found = false;
string instruction = "";

bool check(string barcode, string instruction) {
    int barcodeIdx = 0, instructionIdx = 0;
    while (barcodeIdx < (int)barcode.size()) {
        if (barcode[barcodeIdx] != '?' && barcode[barcodeIdx] != instruction[instructionIdx]) return false;

        barcodeIdx++;
        instructionIdx = (instructionIdx+1 >= (int)instruction.size() ? 0 : instructionIdx+1);
    }

    return true;
}

void generateStrings(const string& chars, int targetLength, string barcode, string current = "") {
    if (found) return;

    if ((int)current.length() == targetLength) {
        if (check(barcode, current)) {
            found = true;
            instruction = current;
        }
        return;
    }

    for (char c : chars) {
        generateStrings(chars, targetLength, barcode, current + c);
    }
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    ifstream file("4.txt");
    if (!file) {
        cout << "Could not open input file" << "\n";
        return 0;
    }

    map<char, int> m;
    ll ans = 0;
    string s;
    while (file >> s) {
        for (int i = 0; i < (int)s.size(); i++) {
            if (s[i] != '?') {
                m[s[i]]++;
            }
        }

        string chars = "";
        for (auto it = m.begin(); it != m.end(); it++) {
            chars += it->first;
        }

        if ((int)chars.size() == 0) {
            ans++;
            continue;
        }

        for (int i = 1; i <= (int)s.size(); i++) {
            generateStrings(chars, i, s);
            if (found) {
                ans += (int)instruction.size();
                break;
            }
        }

        found = false;
        instruction = "";
        m.clear();
    }

    cout << ans << "\n";

    return 0;
}