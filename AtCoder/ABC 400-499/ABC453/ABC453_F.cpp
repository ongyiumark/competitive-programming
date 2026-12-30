/* https://atcoder.jp/contests/abc453/tasks/abc453_f */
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
  int n, k; cin >> n >> k;
  vector<vi> adj(n);
  for (int i = 0; i < n-1; i++) {
    int u, v; cin >> u >> v;
    u--; v--;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  vi c(k);
  for (int &x : c) cin >> x;

  int L = 0;
  for (int i = 0; i < n; i++) {
    L += (adj[i].size() == 1); // count leaves
  }

  vi leaf_sz(n);
  auto compute_leaf_sz = [&](this auto&& self, int u, int p) -> void {
    leaf_sz[u] = (adj[u].size() == 1);
    for (int v : adj[u]) {
      if (v == p) continue;
      self(v, u);
      leaf_sz[u] += leaf_sz[v];
    }
  };
  compute_leaf_sz(0, -1);

  auto find_centroid = [&](this auto&& self, int u, int p) -> int {
    for (int v : adj[u]) {
      if (v == p) continue;
      if (leaf_sz[v] <= L/2) continue;
      return self(v, u);
    }
    return u;
  };
  int centroid = find_centroid(0, -1);

  vi leaves;
  auto dfs = [&](this auto && self, int u, int p) -> void {
    if (adj[u].size() == 1) leaves.push_back(u);
    for (int v : adj[u]) {
      if (v == p) continue;
      self(v, u);
    }
  };
  dfs(centroid, -1);

  vi ans(n);
  ll leaf_color_cnt = 0;
  vi leaf_colors;
  for (int j = 0; j < k && leaf_color_cnt < L; j++) {
    if (c[j] >= 2) {
      leaf_color_cnt += c[j];
      leaf_colors.push_back(j);
    }
  }
  if (leaf_color_cnt < L) {
    cout << -1 << "\n";
    return;
  }
  int m = leaf_colors.size();

  for (int j = 0; j < m && j < L/2; j++) {
    ans[leaves[j]] = ans[leaves[j+L/2]] = leaf_colors[j]+1;
    c[leaf_colors[j]] -= 2;
  }
  if (m > L/2) {
    ans[centroid] = ans[leaves[L-1]] = leaf_colors[m-1]+1;
    c[leaf_colors[m-1]] -= 2;
  }
  for (int i = 0, j = 0; i < L; i++) {
    if (ans[leaves[i]] != 0) continue;
    while(c[leaf_colors[j]] == 0) j++;
    ans[leaves[i]] = leaf_colors[j]+1;
    c[leaf_colors[j]]--;
  }
  for (int i = 0, j = 0; i < n; i++) {
    if (ans[i] != 0) continue;
    while (c[j] == 0) j++;
    ans[i] = j+1;
    c[j]--;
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
