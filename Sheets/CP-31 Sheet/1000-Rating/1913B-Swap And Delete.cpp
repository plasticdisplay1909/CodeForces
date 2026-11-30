#include <bits/stdc++.h>
using namespace std;

#define meow ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);

void solve() {
    string s;
    cin >> s;

    // Count how many zeroes and ones are available in the whole string.
    int zero = 0, one = 0;
    for (char c : s) {
        if (c == '0') {
            zero++;
        } else {
            one++;
        }
    }

    // Initially, assume we may need to delete every character.
    int cost = (int)s.size();

    // We try to keep a prefix of s.
    // Every kept '0' needs an available '1' to pair with it,
    // and every kept '1' needs an available '0'.
    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] == '0') {
            // This '0' consumes one available '1'.
            if (one > 0) {
                one--;
                cost--;
            } else {
                // No '1' is left to match this '0'.
                break;
            }
        } else {
            // This '1' consumes one available '0'.
            if (zero > 0) {
                zero--;
                cost--;
            } else {
                // No '0' is left to match this '1'.
                break;
            }
        }
    }

    // 'cost' is the number of characters that must be deleted.
    cout << cost << '\n';
}

int main() {
    meow

    int t;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}
