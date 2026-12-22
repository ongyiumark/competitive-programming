/* https://codeforces.com/contest/1985/problem/E */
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
  ll x, y, z, k; cin >> x >> y >> z >> k;
  // a * b * c = k
  // 1 <= a <= x, 1 <= b <= y, 1 <= c <= z
  // Answer = (x-a+1)*(y-b+1)*(z-c+1)

  ll ans = 0;
  for (ll a = 1; a <= x && a <= k; a++) {
    if (k % a != 0) continue;
    ll area = k/a;
    for (ll b = max(1LL, area/z); b <= y && b <= area; b++) {
      if (area % b != 0) continue;
      ll c = area/b;
      if (c > z) continue;

      ans = max(ans, (x-a+1)*(y-b+1)*(z-c+1));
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
