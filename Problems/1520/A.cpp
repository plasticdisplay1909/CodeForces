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
    int n; string s; cin>>n>>s;

    int i=0;
    vi a(26,0);
    while (i<n) {
        char c=s[i];
        if (a[c-'A']!=0) {
            cout<<"No\n"; 
            return ;
        }

        a[c-'A']=1;
        while (i<n and s[i]==c) i++;
    }
    cout<<"Yes\n"; return ;
}

int main() {
    meow
    int t; cin>>t;
    while (t--) solve();
    return 0;
}
