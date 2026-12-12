#include <bits/stdc++.h>
#define ll long long
using namespace std;

struct SegTree {
    static constexpr pair<ll,array<int, 41>> NEUTRAL{0,{}}; // 0 for sum, LLONG_MAX for min, LLONG_MIN for max
    int n;
    vector<pair<ll,array<int, 41>>> tree;

    pair<ll, array<int, 41>> merge(const pair<ll, array<int, 41>>& a, const pair<ll, array<int, 41>>& b) {
      pair<ll, array<int, 41>> res{};
      res.first = a.first + b.first;
      ll x = 0;
      for (int i = 1; i < 41; i++) {
          res.first += a.second[i] * x;
          x += b.second[i];
          res.second[i] = a.second[i] + b.second[i];
      }
      return res;
    }
    SegTree(int n) : n(n), tree(4 * n, NEUTRAL) {}

    SegTree(const vector<ll>& a) : n((int)a.size()), tree(4 * n, NEUTRAL) {
        if (n > 0) build(a, 1, 0, n - 1);
    }

    void build(const vector<ll>& a, int node, int l, int r) {
      if (l == r) {
        tree[node] = NEUTRAL;
        tree[node].second[a[l]] = 1;
        return;
      }
      int mid = (l + r) / 2;
      build(a, 2 * node, l, mid);
      build(a, 2 * node + 1, mid + 1, r);
      tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    void update(int node, int l, int r, int idx, ll val) {
      if (l == r) {
        tree[node] = NEUTRAL;
        tree[node].second[val] = 1;
        return;
      }
      int mid = (l + r) / 2;
      if (idx <= mid)
          update(2 * node, l, mid, idx, val);
      else
          update(2 * node + 1, mid + 1, r, idx, val);
      tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    pair<ll, array<int, 41>> query(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return NEUTRAL;       // Completely outside
        if (ql <= l && r <= qr) return tree[node];  // Completely inside
        int mid = (l + r) / 2;
        pair<ll, array<int, 41>> left_res = query(2 * node, l, mid, ql, qr);
        pair<ll, array<int, 41>> right_res = query(2 * node + 1, mid + 1, r, ql, qr);
        return merge(left_res, right_res);
    }

    // Wrappers (0-indexed, inclusive [ql, qr])
    void update(int idx, ll val) { update(1, 0, n - 1, idx, val); }
    pair<ll, array<int, 41>> query(int ql, int qr) { return query(1, 0, n - 1, ql, qr); }
};

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, q;
    cin >> n >> q;
    vector<ll> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    SegTree st(a);

    while (q--) {
        int type;
        cin >> type;
        if (type == 2) {
            int idx; ll val;
            cin >> idx >> val;
            st.update(idx - 1, val);
        } else {
            int l, r;
            cin >> l >> r;         
            cout << st.query(l - 1, r - 1).first << '\n';
        }
    }
    return 0;
}