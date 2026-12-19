/* https://codeforces.com/contest/2014/problem/C */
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

void testcase() {
  int n; cin >> n;
  vi a(n);
  for (int &x : a) cin >> x;

  /*
  avg = (a_1 + ... + a_n + x)/n
  
  a_i < avg/2
  iff 2 * a_i * n < (a_1 + ... + a_n + x)
  iff 2 * a_i * n < S + x 
  */

  ll S = 0;
  for (int &x : a) S += x;
  ranges::sort(a);

  ll goal = 2LL * a[n/2] * n;

  // Find k such that goal < S + k
  ll ans = goal - S + 1;
  if (n <= 2) cout << -1 << "\n";
  else cout << max(0LL, ans) << "\n";
}
int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while (t--) testcase();
  return 0;
}
