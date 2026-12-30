/* https://atcoder.jp/contests/abc350/tasks/abc350_d */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n, m; cin >> n >> m;
  vector<vi> adj(n);
  for (int i = 0; i < m; i++) {
    int a, b; cin >> a >> b;
    a--; b--;
    adj[a].push_back(b);
    adj[b].push_back(a);
  }

  vector<uint8_t> vis(n);
  auto dfs = [&](this auto&& self, int u) -> int {
    vis[u] = 1;
    int res = 1;
    for (int v : adj[u]) {
      if (vis[v]) continue;
      res += self(v);
    }
    return res;
  };

  ll edges = 0;
  for (int i = 0; i < n; i++) {
    if (vis[i]) continue;
    int sz = dfs(i);
    edges += 1LL * sz * (sz - 1) / 2;
  }
  edges -= m;
  cout << edges << "\n";

  return 0;
}
