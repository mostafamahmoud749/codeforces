#include <bits/stdc++.h>
#define ll long long
using namespace std;

/*
 * Lazy Segment Tree (0-indexed, inclusive [ql, qr])
 * Default: Range Add + Range Sum
 *
 * Quick changes:
 * - Range Add + Range Min:
 *     NEUTRAL = LLONG_MAX, NO_OP = 0
 *     merge: return min(a, b);
 *     apply: tree[node] += val; lazy[node] += val;
 * - Range Assign + Range Sum:
 *     NEUTRAL = 0, NO_OP = LLONG_MIN
 *     merge: return a + b;
 *     apply: tree[node] = val * (r - l + 1); lazy[node] = val;
 * - Range Assign + Range Min:
 *     NEUTRAL = LLONG_MAX, NO_OP = LLONG_MIN
 *     merge: return min(a, b);
 *     apply: tree[node] = val; lazy[node] = val;
 */

struct LazySegTree {
    static constexpr array<ll, 4> NEUTRAL = {0, 0, 0, 0}; // 0 for sum, LLONG_MAX for min, LLONG_MIN for max
    static constexpr ll NO_OP = -1e18;   // 0 for add, LLONG_MIN for assign
    int n;
    vector<array<ll, 4>> tree;
    vector<ll> lazy;

    array<ll, 4> merge(array<ll, 4>& a, array<ll, 4>& b) {
        return {
        max({a[0], b[0], a[2] + b[1]}),
        max(a[1], a[3] + b[1]),
        max(b[2], b[3] + a[2]),
        a[3] + b[3]
    };
    }

    // Apply pending operation `val` to `node` covering [l, r]
    void apply(int node, int l, int r, ll val) {
        ll total = val * (r - l + 1);
        ll x = max(0LL,total);
        tree[node] = {x,x,x,total}; // For min/max: tree[node] += val;
        lazy[node] = val;               // For assign:  lazy[node] = val;
    }

    // Push `node`'s pending tag down to its two children
    void push(int node, int l, int r) {
        if (lazy[node] == NO_OP) return;
        int mid = (l + r) / 2;
        apply(2 * node, l, mid, lazy[node]);
        apply(2 * node + 1, mid + 1, r, lazy[node]);
        lazy[node] = NO_OP;
    }

    LazySegTree(int n) : n(n), tree(4 * n, NEUTRAL), lazy(4 * n, NO_OP) {}

    LazySegTree(const vector<ll>& a) : n((int)a.size()), tree(4 * n, NEUTRAL), lazy(4 * n, NO_OP) {
        if (n > 0) build(a, 1, 0, n - 1);
    }

    void build(const vector<ll>& a, int node, int l, int r) {
        if (l == r) {
            tree[node] = {a[l],a[l],a[l],a[l]};
            return;
        }
        int mid = (l + r) / 2;
        build(a, 2 * node, l, mid);
        build(a, 2 * node + 1, mid + 1, r);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    void update(int node, int l, int r, int ql, int qr, ll val) {
        if (qr < l || r < ql) return;              // Completely outside
        if (ql <= l && r <= qr) {                  // Completely inside
            apply(node, l, r, val);
            return;
        }
        push(node, l, r);                          // Push BEFORE visiting children
        int mid = (l + r) / 2;
        update(2 * node, l, mid, ql, qr, val);
        update(2 * node + 1, mid + 1, r, ql, qr, val);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    array<ll, 4> query(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return NEUTRAL;      // Completely outside
        if (ql <= l && r <= qr) return tree[node]; // Completely inside
        push(node, l, r);                          // Push BEFORE visiting children
        int mid = (l + r) / 2;
        array<ll, 4> left_res = query(2 * node, l, mid, ql, qr);
        array<ll, 4> right_res = query(2 * node + 1, mid + 1, r, ql, qr);
        return merge(left_res, right_res);
    }

    // Wrappers (0-indexed, inclusive [ql, qr])
    void update(int ql, int qr, ll val) { update(1, 0, n - 1, ql, qr, val); }
    array<ll, 4> query(int ql, int qr) { return query(1, 0, n - 1, ql, qr); }
};

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, q;
    cin >> n >> q;

    LazySegTree st(vector<ll>(n, 0));

    while (q--) {

      int l, r; ll val;
      cin >> l >> r >> val; 
      st.update(l, r - 1, val);


      cout << st.query(0, n - 1)[0] << '\n';
    }
    return 0;
}
