#include <bits/stdc++.h>
using namespace std;

const int INF = 16;
bool is_colinear(int x1, int y1, int x2, int y2, int x3, int y3) {
    return (long long)(x2 - x1) * (y3 - y1) == (long long)(y2 - y1) * (x3 - x1);
}

void solve() {
    int n;
    cin >> n;
    vector<pair<int, int>> points(n);
    for (int i = 0; i < n; i++) {
        cin >> points[i].first >> points[i].second;
    }
    vector<vector<int>> line(n, vector<int>(n, 0));
    for (int i = 0; i < n; i++) {
        line[i][i] = 1 << i;
        for (int j = i + 1; j < n; j++) {
            int mask = (1 << i) | (1 << j);
            for (int k = 0; k < n; k++) {
                if (k == i || k == j) continue;
                if (is_colinear(points[i].first, points[i].second,
                                points[j].first, points[j].second,
                                points[k].first, points[k].second)) {
                    mask |= 1 << k;
                                }
            }
            line[i][j] = line[j][i] = mask;
        }
    }
    vector<int> dp(1 << n, INF);
    dp[0] = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (dp[mask] == INF) continue;
        int first = -1;
        for (int i = 0; i < n; i++) {
            if (!(mask & (1 << i))) {
                first = i;
                break;
            }
        }
        if (first == -1) continue;

        for (int j = first; j < n; j++) {
            int new_mask = mask | line[first][j];
            dp[new_mask] = min(dp[new_mask], dp[mask] + 1);
        }
    }

    cout << dp[(1 << n) - 1] << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    while (t--) {
        solve();
    }
    return 0;
}