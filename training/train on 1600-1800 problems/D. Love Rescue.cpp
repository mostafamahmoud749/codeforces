#include <bits/stdc++.h>
#define ll long long
using namespace std;

bool bfs(vector<vector<int>>& adj,int a, int b) {
  vector<bool> visited (26,false);
  queue<int> q;
  q.push(a);
  visited[a] = true;

  while (!q.empty()) {
    int v = q.front();
    q.pop();

    for (auto u:adj[v]) {
      if (!visited[u]) {
        visited[u] = true;
        q.push(u);
      }
    }
  }

  return visited[b] ? true : false; 
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin>> n;

    vector<char> a(n,'a');
    vector<char> b(n,'a');
    
    for (int i=0; i<n ; i++) cin>> a[i];
    for (int i=0; i<n ; i++) cin>> b[i];

    vector<vector<int>> adj(26);

    vector<pair<char,char>> res;

    for (int i=0; i<n; i++) {
      if (a[i] == b[i]) continue;
      bool inadj = bfs(adj,a[i] - 'a',b[i] - 'a');

      if (inadj) continue;

      res.push_back({a[i],b[i]});
      adj[a[i]-'a'].push_back(b[i]-'a');
      adj[b[i]-'a'].push_back(a[i]-'a');

    }

    cout<< res.size() << "\n";

    for (int i=0; i<res.size() ; i++) {
      cout<< res[i].first << ' ' << res[i].second << "\n";
    }

    return 0;
}