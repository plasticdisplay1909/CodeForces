#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n,k; cin>>n>>k;
    vector<int> a(n+1,0);

    for(int i=1;i<=n;i++) {
        int x; cin>>x;
        a[i]=a[i-1]+x;
    }

    int ans=0;
    for(int i=1;i<=n;i++) {
        // First prefix sum exceeding the allowed time
        int j=upper_bound(a.begin(),a.end(),a[i-1]+k)-a.begin();
        ans=max(ans,j-i);
    }

    cout<<ans;
}
