/* https://atcoder.jp/contests/abc489/tasks/abc489_d */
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

  int n; cin >> n;
  vi a(n);
  for (int &x : a) cin >> x;

  vector<uint8_t> vis(n+1, 0);
  vi ts(n+1);
  auto dfs = [&](this auto&& self, int u, int stamp) -> int {
    vis[u] = 1;
    ts[u] = stamp;
    int v = a[u-1];

    int res = 0;
    if (vis[v] == 0) res = self(v, stamp+1);
    else if (vis[v] == 1) res = stamp - ts[v] + 1;
    else res = 0;
    
    vis[u] = 2;

    return res;
  };

  int ans = 0;
  for (int i = 1; i <= n; i++) {
    if (vis[i] == 2) continue;
    ans += dfs(i, 0);
  }
  cout << ans << "\n";

  return 0;
}
