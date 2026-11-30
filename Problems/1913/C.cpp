
#include <bits/stdc++.h>
using namespace std;

#define meow ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
#define rep(i,a,b) for(int i=a;i<b;i++)


void solve() {
    int m; cin>>m;

    // count[i] stores the number of available elements equal to 2^i.
    vector<int> count(30,0);

    while (m--) {
        int t,v; cin>>t>>v;

        if (t==1) {
            // ADD query: insert one occurrence of 2^v.
            count[v]++;
        }
        else {
            // GET query: check whether some subset has sum v.
            if (v==0) {
                cout<<"Yes\n";
                continue;
            }

            // carry = number of 2^i units obtained by combining
            // unused pairs of elements from the previous level.
            int carry=0;

            bool cond=true;

            // Process the binary representation from LSB to MSB.
            rep(i,0,30) {

                // Total available units of value 2^i.
                int available=count[i]+carry;

                // If bit i of the target is 1, we must use
                // at least one element of value 2^i.
                if (v%2==1) {

                    // No available element means this bit
                    // cannot be formed.
                    if (not available) {
                        cond=false;
                        break;
                    }

                    // Use one element to satisfy this bit.
                    available--;
                }

                // Every two unused elements of value 2^i
                // can be combined into one element of value 2^(i+1).
                carry=available/2;

                // Move to the next bit of the target.
                v>>=1;

                // No higher bits remain in the target.
                if (v==0) break;
            }

            cout<<(cond ? "Yes\n" : "No\n");
        }
    }
}

int main() {
    meow      // Fast input output
    solve();
    return 0;
}
