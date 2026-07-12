#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
const int MOD = 998244353;

int fa[N];
int sz[N];
long long pow2[N];
void build(int n) {
    for (int i = 1; i <= n; i++) {
        fa[i] = i;
        sz[i] = 1;
    }
}
int find(int x) {
    while (fa[x] != x) {
        fa[x] = fa[fa[x]];
        x = fa[x];
    }
    return x;
}
void unite(int x, int y) {
    x = find(x);
    y = find(y);
    if (x == y) return;

    if (sz[x] < sz[y]) swap(x, y);
    fa[y] = x;
    sz[x] += sz[y];
}

void solve() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n, m;
    cin >> n >> m;
    pow2[0] = 1;
    for (int i = 1; i <= n; i++) {
        pow2[i] = pow2[i-1] * 2 % MOD;
    }
    build(n);
    for (int i = 0; i < m; i++) {
        int x, y;
        cin >> x >> y;
        unite(x, y);
    }
    
    long long ans = 1;
    for (int i = 1; i <= n; i++) {
        if (fa[i] == i) {
            ans = ans * (pow2[sz[i]] - 1 + MOD) % MOD;
        }
    }
    cout << ans << '\n';
}

int main() {
    solve();
    return 0;
}