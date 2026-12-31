/* https://codeforces.com/contest/2294/problem/D */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

constexpr int INF = 1e8;

void testcase() {
  int n; cin >> n;
  vi a(n);
  for (int &x : a) cin >> x;

  vi dp((1<<7), INF); // dp[mask] = min elements to make mask with ORs
  dp[0] = 0;
  for (int i = 0; i < n; i++) {
    for (int mask = (1<<7)-1; mask >= 0; mask--) {
      dp[mask|a[i]] = min(dp[mask|a[i]], dp[mask]+1);
    }
  }

  int all_or = 0;
  for (int i = 0; i < n; i++) {
    all_or |= a[i];
  }

  int ans = 0;
  for (int b = 0; b < 7; b++) {
    int pref_or = 0, pref_cnt = 0;
    for (int i = 0; i < n; i++) {
      if ((a[i] >> b) & 1) {
        pref_or |= a[i];
        pref_cnt++;
      }
    }

    if (pref_cnt == 0) continue;
    for (int mask = 0; mask < (1<<7); mask++) {
      if (dp[mask] == INF) continue;
      if ((mask >> b) & 1) continue;
      if (((mask | pref_or) >> (b+1)) == (all_or >> (b+1))) {
        ans = max(ans, n-pref_cnt-dp[mask]);
      }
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
