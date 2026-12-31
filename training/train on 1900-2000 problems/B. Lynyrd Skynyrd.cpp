#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int LOG = 20;
const ll NEUTRAL = 0;

vector<vector<int>> adj;
vector<vector<int>> up;    

void dfs(int v, int p) {
    up[0][v] = p;
    for (int k = 1; k < LOG; k++) {
        up[k][v] = up[k - 1][up[k - 1][v]];
    }
    for (int u : adj[v]) {
        if (u != p) {
            dfs(u, v);
        }
    }
}

int jump(int v, ll k) {
    for (int i = 0; i < LOG; i++) {
        if ((k >> i) & 1) {
            v = up[i][v];
        }
    }
    return v;
}

struct SparseTable {
    static constexpr ll NEUTRAL = LLONG_MAX; // Only used by queryLog()
    int n, K;
    vector<int> lg;
    vector<vector<ll>> st;

    ll merge(ll a, ll b) {
        return min(a, b); // Change operation here
    }

    SparseTable() : n(0), K(0) {}

    SparseTable(const vector<ll>& a) {
        build(a);
    }

    void build(const vector<ll>& a) {
        n = (int)a.size();
        if (n == 0) return;

        lg.assign(n + 1, 0);
        for (int i = 2; i <= n; i++) lg[i] = lg[i / 2] + 1;

        K = lg[n] + 1;
        st.assign(K, vector<ll>(n));
        st[0] = a;

        for (int k = 1; k < K; k++) {
            for (int i = 0; i + (1 << k) <= n; i++) {
                st[k][i] = merge(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
            }
        }
    }

    // O(1) query — ONLY for idempotent ops (min, max, gcd, &, |)
    ll query(int l, int r) {
        int k = lg[r - l + 1];
        return merge(st[k][l], st[k][r - (1 << k) + 1]);
    }

    // O(log n) query — works for ANY associative op (sum, xor, etc.)
    ll queryLog(int l, int r) {
        ll res = NEUTRAL;
        for (int k = K - 1; k >= 0; k--) {
            if ((1 << k) <= r - l + 1) {
                res = merge(res, st[k][l]);
                l += (1 << k);
            }
        }
        return res;
    }
};

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n,m,q;
    cin >> n >> m >>q;

    vector<int> p(n);
    vector<int> a(m);
    vector<int> nexr(n+1);
    vector<vector<int>> indxs(n+1);

    up.assign(LOG, vector<int>(m + 2, 0));
    adj.resize(m+2);

    for (int i=0;i<n;i++) cin >>p[i];
    for (int i=0;i<m;i++) {
      cin >>a[i];
      indxs[a[i]].push_back(i+1);
    }

    for (int i=1; i<=n ;i++) nexr[p[i-1]] = p[i%n];

    // for (int i=1; i<=n ;i++) cout<< nexr[i];

    for (int i=1; i<=m ; i++) {
      auto &v = indxs[nexr[a[i - 1]]];
      int fr,idx = upper_bound(v.begin(),v.end(),i) - v.begin();
      
      fr = idx == v.size() ? m+1 : v[idx];

      adj[fr].push_back(i);
      adj[i].push_back(fr);
    }

    dfs(m+1,m+1);

    vector<ll> end(m+1,m+1);
    for (int i = 1; i <= m; i++) end[i] = jump(i, n-1);
    SparseTable spt(end);

    while (q--) {
      int l,r;
      cin >> l >> r;

      cout << (spt.query(l,r) <= r ? 1 : 0);
    }

    return 0;
}
