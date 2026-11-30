#include <bits/stdc++.h>
using namespace std;

using vi=vector<int>;
#define meow ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);

void solve() {
    int n,k; cin>>n>>k;
    string s; cin>>s;

    vi a(26,0);
    for (char c:s) a[c-'a']++;

    int odd=0;
    for (int i:a) if (i%2==1) odd++;
    
    cout<<(odd<=k+1 ? "Yes\n" : "No\n");
}

int main() {
    meow
    int t; cin>>t;
    while (t--) solve();
    return 0;
}
