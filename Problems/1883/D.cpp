#include <bits/stdc++.h>
using namespace std;

#define meow ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);

void solve() {
    int t; cin>>t;
    multiset<int> left,right;

    while (t--) {
        char c; int a,b; cin>>c>>a>>b;

        if (c=='+') {
            left.insert(a),right.insert(b);
        } else {
            left.erase(left.find(a)),right.erase(right.find(b));
        }

        // Only one or no segment exist
        if (left.size()<2) {cout<<"No\n"; continue;}

        // If for maximum left L and minimum right R
        // L>R then it is non-intersecting

        int L=*left.rbegin(),R=*right.begin();

        cout<<(L>R ? "Yes\n" : "No\n") ;
    }
}

int main() {
    meow
    solve();
    return 0;
}
