#include <bits/stdc++.h>
#define ll long long
using namespace std;

map<pair<int,vector<int>>,string> dp;

int n;
string a,b;

string solve(int indx,vector<int>& freq) {
  if (indx>=n) return ""; 
  if (dp.count({indx, freq})) return dp[{indx,freq}];

  int missing=0;
  for (int i=0;i<26 ;i++) missing+=freq[i];
  if (missing == 0) return "";

  string ch1= solve(indx+1,freq);

  string ch2="";
  if (freq[a[indx]-'a'] > 0) {
    freq[a[indx]-'a'] -= 1;
    ch2 = a[indx] + solve(indx+1,freq);
    freq[a[indx]-'a'] += 1;
  }
  
  if ((ch1.size()<missing)) ch1 = "";
  if ((ch2.size()<missing)) ch2 = "";

  if (ch1>ch2) return dp[{indx,freq}] = ch1;
  return dp[{indx,freq}] = ch2;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin>> t;
    while (t--) {
      int  m;
      cin >> n >> m;

      cin>> a>> b;

      vector<int> freq(26);
      for (int i=0; i<m; i++) freq[b[i]-'a']+=1;

      string res = solve(0,freq);
      if (res.size() == m) {
        cout<< res << "\n";
      }else {
        cout<< -1 << "\n";
      }
      dp.clear();
    }
    
    
    return 0;
}
