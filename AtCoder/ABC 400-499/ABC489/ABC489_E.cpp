/* https://atcoder.jp/contests/abc489/tasks/abc489_e */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

struct Fenwick {
  vi tree;
  int n;
  Fenwick(int n) : n(n), tree(n+1) {}

  void update(int i, int v) {
    for (; i <= n; i += (i & -i))
      tree[i] += v;
  }

  int query(int i) const {
    int res = 0;
    for (; i > 0; i -= (i & -i))
      res += tree[i];
    return res;
  }

  int query(int l, int r) const {
    if (l > r) return 0;
    return query(r) - query(l-1);
  }
};

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);
  int n, m; cin >> n >> m;

  vector<vi> events(2*m+1);
  vector<pair<int,int>> a(n+1);
  for (int i = 1; i <= n; i++) {
    int s, l; cin >> s >> l;
    a[i].first = s;
    a[i].second = s+l;
    
    events[s].push_back(i);
    events[s+l].push_back(-i);
  }
  for (int t = 0; t <= 2*m; t++) {
    if ((int)events[t].size() == 0) continue;
    ranges::sort(events[t]);
    ranges::reverse(events[t]); // starts first
  }

  Fenwick ft(2*m);
  ll ans = 0;
  for (int t = 0; t <= 2*m; t++) {
    if ((int)events[t].size() == 0) continue;
    for (int e : events[t]) {
      if (e > 0) {
        ft.update(a[e].second, 1);
      }
      else {
        ll res = ft.query(a[-e].first+m, 2*m);
        ans += res;
        ft.update(a[-e].second, -1);
      }
    }
  }

  cout << ans << "\n";

  return 0;
}
