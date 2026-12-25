/* https://codeforces.com/contest/2304/problem/H */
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
  int n; cin >> n;
  vi c(n);
  for (int &x : c) cin >> x;
  vector<vi> adj(n);
  for (int i = 0; i < n-1; i++) {
    int u, v; cin >> u >> v;
    u--; v--;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  int root = 0;
  for (int i = 0; i < n; i++) {
    if (c[root] < c[i] || (c[root] == c[i] && adj[i].size() == 1)) root = i;
  }

  vi ans(n, 0);
  ans[root] = n;
  int lo_rank = 1, hi_rank = n-1, expected_root_c = 1;

  vi q = {root}, parent(n, -1);
  for (int idx = 0; idx < (int)q.size(); idx++) {
    int u = q[idx];
    for (int v : adj[u]) {
      if (v == parent[u]) continue;
      parent[v] = u;
      int diff = c[u] - c[v];
      if (diff == 1) {
        ans[v] = hi_rank--;
        expected_root_c++;
      }
      else if (diff == 0 && adj[v].size() > 1) {
        ans[v] = lo_rank++;
      }
      else { // non-root leaf must have diff = 1;
        cout << -1 << "\n";
        return;
      }
      q.push_back(v);
    }
  }

  if (c[root] != expected_root_c) {
    cout << -1 << "\n";
    return;
  }

  for (int i = 0; i < n; i++) {
    cout << ans[i] << " \n"[i == n-1];
  }
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while (t--) testcase();

  return 0;
}
