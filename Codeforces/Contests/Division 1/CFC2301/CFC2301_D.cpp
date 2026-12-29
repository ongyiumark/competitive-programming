/* https://codeforces.com/contest/2301/problem/D */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

template <class T>
using min_pq = priority_queue<T, vector<T>, greater<T>>;

constexpr ll INF = 4e18;

void testcase() {
  int n, m; cin >> n >> m;
  vll a(n), b(m);
  for (ll &x : a) cin >> x;
  for (ll &x : b) cin >> x;

  // picking from the same array only keeps the last value chosen
  ranges::sort(a, greater<ll>()); 
  ranges::sort(b, greater<ll>());

  vll pa(n+1), pb(m+1);
  for (int i = 0; i < n; i++) {
    pa[i+1] = pa[i] + a[i];
  }
  for (int j = 0; j < m; j++) {
    pb[j+1] = pb[j] + b[j];
  }

  ll ans = -INF;
  for (int a_cnt = 1; a_cnt <= n; a_cnt++) {
    for (int b_cnt = a_cnt-1; b_cnt <= a_cnt; b_cnt++) {
      if (b_cnt < 1 || b_cnt > m) continue;
      ll res = 2*pa[a_cnt-1] + a[a_cnt-1] + 2 * pb[b_cnt];
      ans = max(ans, res);
    }
  }

  for (int b_cnt = 1; b_cnt <= m; b_cnt++) {
    for (int a_cnt = b_cnt-1; a_cnt <= b_cnt; a_cnt++) {
      if (a_cnt < 1 || a_cnt > n) continue;
      ll res = 2*pa[a_cnt] + 2*pb[b_cnt-1] + b[b_cnt-1];
      ans = max(ans, res);
    }
  }

  cout << ans << "\n";
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while (t--) testcase();

  return 0;
}
