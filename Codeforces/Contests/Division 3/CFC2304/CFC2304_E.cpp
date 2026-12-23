/* https://codeforces.com/contest/2304/problem/E */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <array>
#include <cstdlib>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

void testcase() {
  int n; cin >> n;
  vll a(n);
  for (ll &x : a) cin >> x;
  vector<array<ll, 2>> dp(n, {0,0});
  dp[1][0] = dp[1][1] = llabs(a[0]-a[1]);
  for (int i = 2; i < n; i++) {
    dp[i][0] = min(dp[i-1][0] + llabs(a[i-1]-a[i]), dp[i-1][1] + llabs(a[i-2]-a[i]));

    dp[i][1] = dp[i-2][0] + llabs(a[i-2]-a[i]) + llabs(a[i]-a[i-1]);
    if (i >= 3) dp[i][1] = min(dp[i][1], dp[i-2][1] + llabs(a[i-3]-a[i]) + llabs(a[i]-a[i-1]));
  }

  ll ans = min(dp[n-1][0], dp[n-1][1]);
  cout << ans << "\n";
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while (t--) testcase();

  return 0;
}
