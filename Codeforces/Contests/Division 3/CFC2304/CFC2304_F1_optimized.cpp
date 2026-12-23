/* https://codeforces.com/contest/2304/problem/F1 */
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
  int n; cin >> n;
  vll a(n);
  for (int i = 0; i < n; i++) {
    ll x, h; cin >> x >> h;
    a[i] = x+h;
  }

  ll curr_max = a[0];
  for (int i = 1; i < n-1; i++) {
    if (a[i] <= curr_max + 1) curr_max = max(curr_max, a[i]);
  }

  if (a[n-1] > curr_max + 1) cout << -1 << "\n";
  else cout << max(0LL, a[n-1]-a[0]) << "\n";
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while (t--) testcase();

  return 0;
}