#include <bits/stdc++.h>
#define ll long long
using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, q;
    cin >> n >> q;

    const int LOG = 20; // 20 for k <= 1e6, 30 for k <= 1e9, 60 for k <= 1e18
    vector<vector<int>> up(LOG, vector<int>(n + 1, 0));

    // Base: 1 step from each node (parent / next)
    for (int i = 1; i <= n; i++) {
        cin >> up[0][i];
    }

    // Build: 2^k steps = two jumps of 2^(k - 1)
    for (int k = 1; k < LOG; k++) {
        for (int i = 1; i <= n; i++) {
            up[k][i] = up[k - 1][up[k - 1][i]];
        }
    }

    // Query: jump k steps from node v
    while (q--) {
        int v;
        ll k;
        cin >> v >> k;
        for (int i = 0; i < LOG; i++) {
            if ((k >> i) & 1) {
                v = up[i][v];
            }
        }
        cout << v << '\n';
    }
    return 0;
}
