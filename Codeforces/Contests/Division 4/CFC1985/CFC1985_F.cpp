/* https://codeforces.com/contest/1985/problem/F */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;


const int MAX_N = 2e5;
void testcase() {
  int h, n; cin >> h >> n;
  vi a(n), c(n);
  for (int &x : a) cin >> x;
  for (int &x : c) cin >> x;

  // Worst case: a_i = 1, c_i = 2e5
  // Turn 1: n, Turn 2e5+1: n
  // Max Turns: (ceil(h/n)-1)*(2e5) + 1
  ll lo = 1;
  ll hi = (ll)((h+n-1)/n-1)*MAX_N + 1LL;

  auto valid = [&](ll turns) {
    ll damage = 0;
    for (int i = 0; i < n; i++) {
      damage += ((turns-1)/c[i]+1)*a[i];
      if (damage >= h) return true;
    }
    return false;
  };
  
  ll ans = hi;
  while (lo <= hi) {
    ll mid = hi - (hi-lo)/2;
    if (valid(mid)) {
      ans = mid;
      hi = mid-1;
    }
    else lo = mid+1;
  }

  cout << ans << "\n";
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while (t--) {
    testcase();
  }

  return 0;
}
