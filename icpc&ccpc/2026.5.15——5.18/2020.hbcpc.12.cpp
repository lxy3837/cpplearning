#include<bits/stdc++.h>
using namespace std;
#define ll long long

void solve() {
    ll a, b, c, d, e;
    cin >> a >> b >> c;
    ll tempa = b, tempb = c;
    while (a--) {
        ll x, y;
        ll d, e;
        cin >> d >> e;
        x = tempa * d / 1000000000;
        y = tempb * e / 1000000000;
        if (x == 0 && y == 0)
            break;
        tempa -= x;
        tempb -= y;
    }
    if (b - tempa < c - tempb) {
        cout << "Northy" << endl;
    } else {
        cout << "Rilly" << endl;
    }
}


int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
}
