/* https://codeforces.com/contest/2304/problem/F2 */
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

constexpr int INF = 1e9;

void testcase() {
  int n, k; cin >> n >> k;
  vll a(n);
  for (int i = 0; i < n; i++) {
    ll x, h; cin >> x >> h;
    a[i] = x+h;
  }
  if (max(0LL, a[n-1]-a[0]-1) > (n-2)/(k+1)) {
    cout << -1 << "\n";
    return;
  }
  ll res = max(0LL, a[n-1]-a[0]);
  if (res <= 1) {
    cout << res << "\n";
    return;
  }

  // a[n-1]-a[0]-2 <= n-2
  // a[n-1]-a[0] <= n
  vi cnt(a[n-1]-a[0]+1); // cnt[i] corresponds to count of a[0]+i
  cnt[0] = INF;
  for (int i = 1; i < n-1; i++) {
    if (a[i] > a[0] && a[i] < a[n-1] && cnt[a[i]-a[0]-1] > 0) {
      cnt[a[i]-a[0]]++;
      cnt[a[i]-a[0]-1]--;
    }
  }

  if (cnt[a[n-1]-a[0]-1] >= k+1) cout << res << "\n";
  else cout << -1 << "\n";
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while (t--) testcase();

  return 0;
}