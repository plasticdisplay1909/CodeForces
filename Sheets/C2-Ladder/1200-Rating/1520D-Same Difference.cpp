#include <bits/stdc++.h>
using namespace std;

using ll=long long;
using pii=pair<int,int>;
using vi=vector<int>;
using vll=vector<ll>;
using vpii=vector<pii>;
using vs=vector<string>;
using vb=vector<bool>;

#define meow ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
#define all(x) (x).begin(),(x).end()
#define rep(i,a,b) for(int i=a;i<b;i++)
#define rrep(i,a,b) for(int i=a;i>b;i--)

const ll INF=1e18;
const ll MOD=1e9+7;

void solve() {
    int n; cin>>n;
    vi a(n);
    rep(i,0,n) {cin>>a[i]; a[i]-=(i+1);}

    // rep(i,0,n) cout<<a[i]<<" "; cout<<"\n";                          //Debug

    map<int,ll> x;
    rep(i,0,n) x[a[i]]++;

    ll count=0;
    // for (auto y:x) cout<<y.first<<" "<<y.second<<"\n";cout<<"\n";             // Debug

    // Output
    for (auto y:x) {if (y.second>1) count+=(y.second*(y.second-1)/2);}
    cout<<count<<"\n"; return;
}

int main() {
    meow
    int t; cin>>t;
    while (t--) solve();
    return 0;
}
