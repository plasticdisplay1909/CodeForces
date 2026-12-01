#include <bits/stdc++.h>
using namespace std;

using ll=long long;
#define meow ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);

ll binpow(ll a, ll b) {
    ll ans=1;
    while (b>0) {
        if (b&1) ans*=a;
        a*=a;
        b>>=1; // Bit shift to the right
    }
    return ans;
}

void solve() {
    int a,b,c; cin>>a>>b>>c;

    // Assuming a>=b
    ll x=binpow(10,a-1);
    ll y=binpow(10,b-1);

    if (b>a) y+=binpow(10,c-1);
    else x+=binpow(10,c-1);

    cout<<x<<' '<<y<<"\n";
}

int main() {
    meow
    int t; cin>>t;
    while (t--) solve();
    return 0;
}
