#include <bits/stdc++.h>
using namespace std;

using ll=long long;
using pii=pair<int,int>;
using vi=vector<int>;
using vll=vector<ll>;
using vpii=vector<pii>;
using vs=vector<string>;
using vb=vector<bool>;
using vvi=vector<vi>;
using si=set<int>;
using sll=set<ll>;

#define meow ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
#define all(x) (x).begin(),(x).end()
#define rep(i,a,b) for(int i=a;i<b;i++)
#define rrep(i,a,b) for(int i=a;i>=b;i--)

const ll INF=1e18;
const ll MOD=1e9+7;
const int N=1e6+7;

void solve() {
    // INput
    int n; string s; cin>>n>>s;

    vi pos;
    rep(i,0,n) {
        if (s[i]=='*') pos.push_back(i);
    }

    int m=pos.size();
    if (m==0) {cout<<"0\n"; return ;}

    rep(i,0,m) pos[i]-=i;

    int median=pos[m/2];
    ll ans=0;
    for (int i:pos) ans+=abs(i-median);
    cout<<ans<<"\n";
}

int main() {
    meow
    int t; cin>>t;
    while (t--) solve();
    return 0;
}
