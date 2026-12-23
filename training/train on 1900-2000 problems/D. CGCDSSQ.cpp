#include <bits/stdc++.h>
#define ll long long
using namespace std;


struct SparseTable {
    static constexpr ll NEUTRAL = LLONG_MAX; // Only used by queryLog()
    int n, K;
    vector<int> lg;
    vector<vector<ll>> st;

    ll merge(ll a, ll b) {
        return __gcd(a, b); // Change operation here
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

    int n, q;
    cin >> n;
    vector<ll> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    SparseTable st(a);
    unordered_map<ll,ll> res;

    for (int i=0; i<n; i++) {
      int j = i;
      while (j<n) {
        int ans = 0,l=j,r=n-1,mid;
        ll g=st.query(i,j);

        while (r>=l) {
          mid =l + int((r-l) / 2);
          if (g==st.query(i,mid)) {
            l=mid+1;
            ans=mid;
          } else {
            r=mid-1;
          }
        }

        res[g] += (ans-j+1);
        j=ans+1;
      }
    }

    cin>> q;
    while (q--) {
        int x;
        cin >> x;
        cout << res[x] << '\n';
    }
    return 0;
}
