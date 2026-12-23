/* https://codeforces.com/contest/2304/problem/F1 */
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

constexpr ll INF = 4e18;

struct SegmentTree {
  int n;
  vll tree;
  SegmentTree(int size) : n(size), tree(2*size, INF) {}

  void update(int p, ll val) {
    for (p += n, tree[p] = min(tree[p], val); p > 1; p >>= 1) {
      tree[p >> 1] = min(tree[p], tree[p ^ 1]);
    }
  }

  // [l, r)
  ll query(int l, int r) const {
    assert(0 <= l && l < r && r <= n);
    ll res = INF;
    for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
      if (l & 1) res = min(res, tree[l++]);
      if (r & 1) res = min(res, tree[--r]);
    }
    return res;
  }
};

void testcase() {
  int n; cin >> n;
  vll x(n), h(n), a(n);
  for (int i = 0; i < n; i++) {
    cin >> x[i] >> h[i];
    a[i] = x[i] + h[i];
  }

  // compress
  vll sa = a;
  for (int i = 0; i < n; i++) {
    sa.push_back(a[i]-1);
  }
  ranges::sort(sa);
  sa.erase(unique(sa.begin(), sa.end()), sa.end());
  
  for (int i = 0; i < n; i++) {
    a[i] = ranges::lower_bound(sa, a[i]) - sa.begin();
  }

  SegmentTree st(2*n+1);
  vll dp(n);
  dp[0] = 0;
  st.update(a[0], dp[0]);
  for (int i = 1; i < n; i++) {
    dp[i] = min(st.query(a[i], 2*n+1), st.query(a[i]-1, 2*n+1)+1);
    st.update(a[i], dp[i]);
  }

  cout << (dp[n-1] == INF ? -1 : dp[n-1]) << "\n";
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while (t--) testcase();

  return 0;
}