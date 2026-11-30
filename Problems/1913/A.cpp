
#include <bits/stdc++.h>
using namespace std;

#define meow ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);


void solve() {
    string s; cin>>s;
    int n=s.size();

    string a="",b="";

    // Start by putting the first digit into the first number.
    int i=1;
    a+=s[0];

    // Include all consecutive zeros after the first digit in 'a'.
    // This ensures that 'a' contains the leading number and its zeros.
    while (i<n and s[i]=='0') {
        a+=s[i];
        i++;
    }

    // Put all remaining digits into the second number.
    while (i<n) {
        b+=s[i];
        i++;
    }

    // Check whether a is strictly smaller than b.
    // If a has more digits, it is necessarily larger.
    // If both have equal length, compare them lexicographically.
    if ((a.size()>b.size()) or (a.size()==b.size() and a>=b)) {
        cout<<"-1\n";
    } else {
        // Valid split: print a and b.
        cout<<a<<' '<<b<<"\n";
    }

}

int main() {
    meow
    int t; cin>>t;
    while (t--) solve();
    return 0;
}
