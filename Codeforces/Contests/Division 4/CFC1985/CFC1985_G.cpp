/* https://codeforces.com/contest/1985/problem/G */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

const ll M = 1'000'000'007;

ll modpow(ll b, ll e, ll m) {
  ll ans = 1;
  while (e > 0) {
    if (e&1) ans = ans*b%m;
    b = b*b%m;
    e >>= 1;
  }
  return ans;
}

void testcase() {
  ll l, r, k; cin >> l >> r >> k;
  if (k >= 10) {
    cout << 0 << "\n";
    return;
  }

  // k <= 9
  // d * k <= 9
  // d <= floor(9/k)
  // d(d+1)^l + ... + d(d+1)^(r-1)
  // [d(d+1)^l] [1 + (d+1) + ... + (d+1)^(r-l-1)]
  // [d(d+1)^l] [(d+1)^(r-l)-1]/d
  // (d+1)^r - (d+1)^l

  ll d = 9/k; // d + 1 to include 0
  ll ans = modpow(d+1, r, M);
  ans -= modpow(d+1, l, M);
  if (ans < 0) ans += M;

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
