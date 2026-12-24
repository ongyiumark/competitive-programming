/* https://codeforces.com/contest/2304/problem/H */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <queue>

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
    if (c[root] == c[i] && adj[i].size() == 1) root = i;
    else if (c[root] < c[i]) root = i; 
  }

  vi ans(n);
  ans[root] = n;
  int lo_rank = 1;
  int hi_rank = n-1;

  vector<uint8_t> seen(n);
  seen[root] = 1;

  queue<int> q;
  q.push(root);
  while(!q.empty()) {
    int u = q.front();
    q.pop();
    for (int v : adj[u]) {
      if (seen[v] == 1) continue;
      seen[v] = 1;
      if (c[u] == c[v]) ans[v] = lo_rank++;
      else ans[v] = hi_rank--;
      q.push(v);
    }
  }

  vi actual_c(n);
  vector<uint8_t> respected(n);
  auto dfs = [&](this auto&& self, int u, int p) -> int {
    int curr_max = 0;
    for (int v : adj[u]) {
      if (v == p) continue;
      curr_max = max(curr_max, self(v, u));
    }
    if (ans[u] > curr_max) respected[u] = 1;
    curr_max = max(curr_max, ans[u]);
    return curr_max;
  };
  dfs(root, -1);

  for (int i = 0; i < n; i++) actual_c[root] += respected[i];

  q.push(root);
  seen[root] = 2;
  while (!q.empty()) {
    int u = q.front();
    q.pop();
    for (int v : adj[u]) {
      if (seen[v] == 2) continue;
      seen[v] = 2;
      if (respected[v]) actual_c[v] = actual_c[u]-1;
      else actual_c[v] = actual_c[u];
      q.push(v);
    }
  }

  if (actual_c == c) {
    for (int i = 0; i < n; i++) {
      cout << ans[i] << " \n"[i == n-1];
    }
  }
  else {
    cout << -1 << "\n";
  }

}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while (t--) testcase();

  return 0;
}
