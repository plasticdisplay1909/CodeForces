#include <bits/stdc++.h>
using namespace std;

#define meow ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);

void solve() {
    string s; cin>>s;

    // Extract each digit and convert it into an integer.
    int a=(s[0]-'0'),b=(s[1]-'0'),c=(s[2]-'0'),d=(s[3]-'0');

    // On the keypad, 0 is located after 9.
    // Therefore, pressing 0 requires 10 moves from 1.
    if (a==0) a=10;
    if (b==0) b=10;
    if (c==0) c=10;
    if (d==0) d=10;

    // Initially, we need 4 presses:
    // One press for each of the four digits.
    int ans=4;

    // Calculate the cursor movement:
    // Start at position 1 and move to the first digit.
    // Then move between consecutive digits.
    ans+=abs(a-1) +abs(b-a) + abs(c-b) +abs(d-c);

    // Print the total number of seconds required.
    cout<<ans<<"\n";
}

int main() {
    meow

    int t; cin>>t;
    while (t--) solve();

    return 0;
}
