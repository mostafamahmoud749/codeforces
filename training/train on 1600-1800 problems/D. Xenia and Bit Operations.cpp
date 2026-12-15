#include <bits/stdc++.h>
#define ll long long
using namespace std;

struct SegTree {
    static constexpr pair<int,int> NEUTRAL = {0,0}; // 0 for sum, LLONG_MAX for min, LLONG_MIN for max
    int n;
    vector<pair<int,int>> tree;

    pair<int,int> merge(pair<int,int> a, pair<int,int> b) {
        if (a.second == 0) return {a.first | b.first,1};
        return {a.first ^ b.first,0}; // Change operation here
    }

    SegTree(int n) : n(n), tree(4 * n, NEUTRAL) {}

    SegTree(const vector<int>& a) : n((int)a.size()), tree(4 * n, NEUTRAL) {
        if (n > 0) build(a, 1, 0, n - 1);
    }

    void build(const vector<int>& a, int node, int l, int r) {
        if (l == r) {
            tree[node] = {a[l],0};
            return;
        }
        int mid = (l + r) / 2;
        build(a, 2 * node, l, mid);
        build(a, 2 * node + 1, mid + 1, r);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    void update(int node, int l, int r, int idx, int val) {
        if (l == r) {
            tree[node] = {val,0};
            return;
        }
        int mid = (l + r) / 2;
        if (idx <= mid)
            update(2 * node, l, mid, idx, val);
        else
            update(2 * node + 1, mid + 1, r, idx, val);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    pair<int,int> query(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return NEUTRAL;       // Completely outside
        if (ql <= l && r <= qr) return tree[node];  // Completely inside
        int mid = (l + r) / 2;
        pair<int,int> left_res = query(2 * node, l, mid, ql, qr);
        pair<int,int> right_res = query(2 * node + 1, mid + 1, r, ql, qr);
        return merge(left_res, right_res);
    }

    // Wrappers (0-indexed, inclusive [ql, qr])
    void update(int idx, int val) { update(1, 0, n - 1, idx, val); }
    pair<int,int> query(int ql, int qr) { return query(1, 0, n - 1, ql, qr); }
};

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, q;
    cin >> n >> q;
    int sz = 1 << n;
    vector<int> a(sz);
    for (int i = 0; i < sz; i++) cin >> a[i];

    SegTree st(a);

    while (q--) {
        int idx, val;
        cin >> idx >> val;
        st.update(idx - 1, val);

        cout << st.query(0, sz - 1).first << '\n';
    }
    return 0;
}