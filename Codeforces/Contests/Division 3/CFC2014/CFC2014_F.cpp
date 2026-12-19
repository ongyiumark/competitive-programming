/* https://codeforces.com/contest/2014/problem/F */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

void testcase() {
  int n; ll c; cin >> n >> c;
  vll a(n);
  for (ll &x : a) cin >> x;
  
  vector<vi> adj(n);
  for (int i = 0; i < n-1; i++) {
    int u, v; cin >> u >> v;
    u--; v--;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  // root tree
  auto dfs = [&](this auto&& self, int u, int p) -> pair<ll,ll> {
    ll u0 = 0, u1 = a[u];

    for (int &v : adj[u]) {
      if (v == p) continue;
      auto [v0, v1] = self(v, u);
      u0 += max(v0, v1);
      u1 += max(v0, v1-2*c);
    }
    
    return {u0, u1};
  };
  auto [f0, f1] = dfs(0, -1);
  cout << max(f0, f1) << "\n";
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while (t--) testcase();

  return 0;
}
