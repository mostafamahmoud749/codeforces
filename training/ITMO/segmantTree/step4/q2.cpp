#include <bits/stdc++.h>
#define ll long long
using namespace std;

  int r;


struct SegTree {
    static constexpr array<ll, 4> NEUTRAL{1,0,0,1}; // 0 for sum, LLONG_MAX for min, LLONG_MIN for max
    int n;
    vector<array<ll, 4>> tree;

    array<ll, 4> merge(array<ll, 4> a, array<ll, 4> b) {
        return {
        (a[0] * b[0] + a[1] * b[2]) % r,
        (a[0] * b[1] + a[1] * b[3]) % r,
        (a[2] * b[0] + a[3] * b[2]) % r,
        (a[2] * b[1] + a[3] * b[3]) % r
    };
    }

    SegTree(int n) : n(n), tree(4 * n, NEUTRAL) {}

    SegTree(const vector<array<ll, 4>>& a) : n((int)a.size()), tree(4 * n, NEUTRAL) {
        if (n > 0) build(a, 1, 0, n - 1);
    }

    void build(const vector<array<ll, 4>>& a, int node, int l, int r) {
        if (l == r) {
            tree[node] = a[l];
            return;
        }
        int mid = (l + r) / 2;
        build(a, 2 * node, l, mid);
        build(a, 2 * node + 1, mid + 1, r);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }


    array<ll, 4> query(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return NEUTRAL;       // Completely outside
        if (ql <= l && r <= qr) return tree[node];  // Completely inside
        int mid = (l + r) / 2;
        array<ll, 4> left_res = query(2 * node, l, mid, ql, qr);
        array<ll, 4> right_res = query(2 * node + 1, mid + 1, r, ql, qr);
        return merge(left_res, right_res);
    }

    // Wrappers (0-indexed, inclusive [ql, qr])
    array<ll, 4> query(int ql, int qr) { return query(1, 0, n - 1, ql, qr); }
};

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, m;
    cin >> r >> n >> m;
    vector<array<ll, 4>> a(n);
    for (int i = 0; i < n; i++){
      ll v1,v2,v3,v4;
      cin >>v1 >> v2 >> v3 >> v4;
      a[i] = {v1%r,v2%r,v3%r,v4%r};
    };

    SegTree st(a);

    while (m--) {
        int l,r;
        cin >> l >> r;

        array<ll, 4> res = st.query(l - 1, r - 1);
        
        cout << res[0] << ' ' << res[1] << "\n" << res[2] << ' ' << res[3] << "\n\n";

    }
    return 0;
}