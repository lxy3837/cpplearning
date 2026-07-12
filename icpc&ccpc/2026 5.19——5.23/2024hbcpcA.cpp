#include <bits/stdc++.h>
#define pii pair<int,int>
#define ll long long
#define MOD 1000000007
using namespace std;

int fpow(int x, int y) {
    ll res = 1;
    for (; y; y >>= 1) {
        if (y & 1) res = (res * x) % MOD;
        x = (x * x) % MOD;
        y >>= 1;
    }
    return res;
}

void solve() {
    int m;
    cin >> m;
    ll ans = 0;
    unordered_map<int, int> mp;
    for (auto i = 0; i <= 9; i++) {
        int sh;
        cin >> sh;
        mp[i] += sh;
    }
    bool emp = true;
    int s;
    for (auto j = 1; j <= 9; j++) {
        if (mp[j] != 0) {
            emp = false;
            s = j;
            break;
        }
    }
    if (emp) {
        cout << 0 << '\n';
        return;
    }
    ans += s;
    mp[s]--;
    m--;
    for (auto k = 0; k <= 9; k++) {
        if (m==0) {
            break;
        }
        while (mp[k] != 0&&m!=0) {
            int r;
            r=min(m,mp[k]);
            ans = (ans * fpow(10,r) + k) % MOD;
            mp[k]-=r;
            m-=r;
        }
    }
    cout << ans << '\n';
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    int t = 1;
    cin >> t;
    while (t--) solve();
    return 0;
}


