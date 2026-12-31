/* https://codeforces.com/contest/1983/problem/E */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

constexpr ll MOD = 1e9+7;

ll modpow(ll b, ll e, ll m) {
  ll ans = 1;
  while (e) {
    if (e&1) ans = ans*b%m;
    b = b*b%m;
    e >>= 1;
  }
  return ans;
}

// p is prime
ll modinv(ll x, ll p) {
  return modpow(x, p-2, p);
}

void testcase() {
  int n, k; cin >> n >> k;
  vll a(n);
  for (ll &x : a) cin >> x; 

  ll special = 0, normal = 0;
  for (int i = 0; i < n; i++) {
    if (i < k) special += a[i];
    else normal += a[i];
  }
  special %= MOD;
  normal %= MOD;

  if (n == k) {
    cout << special << " " << 0 << "\n";
    return;
  }

  ll special_contrib = (n-k+1+1)/2 * special % MOD * modinv(n-k+1, MOD) % MOD;
  ll normal_contrib = (n-k+1)/2 * normal % MOD * modinv(n-k, MOD) % MOD;

  ll alice = (special_contrib + normal_contrib) % MOD;
  ll bob = (special + normal - alice) % MOD;
  if (bob < 0) bob += MOD;
  cout << alice << " " << bob << "\n";
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while(t--) testcase();

  return 0;
}
