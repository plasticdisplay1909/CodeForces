
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, a, b, c;
    cin >> n >> a >> b >> c;

    vector<int> dp(n + 1, -1e9);
    dp[0] = 0;

    for (int i = 1; i <= n; i++) {
        if (i >= a) dp[i] = max(dp[i], 1 + dp[i-a]);
        if (i >= b) dp[i] = max(dp[i], 1 + dp[i-b]);
        if (i >= c) dp[i] = max(dp[i], 1 + dp[i-c]);
    }

    cout << dp[n];
}
