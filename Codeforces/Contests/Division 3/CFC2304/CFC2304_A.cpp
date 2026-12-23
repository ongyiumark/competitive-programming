/* https://codeforces.com/contest/2304/problem/A */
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
  for (ll &x : a) cin >> x;

  ll hi = 0;
  for (ll x : a) hi = max(x, hi);
  
  if (a[0] == hi || a[n-1] == hi) cout << hi-1 << "\n";
  else cout << hi-2 << "\n";
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while (t--) testcase();

  return 0;
}
