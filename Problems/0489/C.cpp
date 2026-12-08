#include <bits/stdc++.h>
using namespace std;
#define meow ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);


// Checks whether the remaining sum can fit in m digits
bool cond(int m, int s) {
    return s >= 0 && s <= 9*m;
}

int main() {
    meow        // Fast input output

    // Input
    int m, s;
    cin >> m >> s;

    // Impossible cases
    if (s > 9*m || (s == 0 && m > 1)) {
        cout << "-1 -1";
        return 0;
    }

    if (s == 0) {
        cout << "0 0";
        return 0;
    }

    // Construct the smallest number
    string small = "";

    // Keep the first digit as small as possible
    int x = max(1, s - 9*(m-1));
    small += char(x + '0');

    int s1 = s - x;

    // Greedily choose the smallest feasible digit
    for (int i = 1; i < m; i++) {
        for (int d = 0; d <= 9; d++) {
            if (cond(m-1-i, s1-d)) {
                small += char(d + '0');
                s1 -= d;
                break;
            }
        }
    }

    // Construct the largest number
    string large = "";

    // Keep the first digit as large as possible
    x = min(9, s);
    large += char(x + '0');

    int s2 = s - x;

    // Greedily choose the largest feasible digit
    for (int i = 1; i < m; i++) {
        for (int d = 9; d >= 0; d--) {
            if (cond(m-1-i, s2-d)) {
                large += char(d + '0');
                s2 -= d;
                break;
            }
        }
    }

    cout << small << ' ' << large;
    return 0;
}
