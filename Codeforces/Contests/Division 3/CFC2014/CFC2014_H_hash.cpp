/* https://codeforces.com/contest/2014/problem/H */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <algorithm>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

void testcase() {
  int n, q; cin >> n >> q;
  vi a(n);
  for (int &x : a) cin >> x;

  vi sa = a;
  ranges::sort(sa);
  vector<uint64_t> h(n);
  for (auto &x : h) x = rng();

  vector<uint64_t> pref(n+1, 0);
  for (int i = 0; i < n; i++) {
    int id = ranges::lower_bound(sa, a[i]) - sa.begin();
    pref[i+1] = pref[i] ^ h[id];
  }
  
  while (q--) {
    int l, r; cin >> l >> r;
    cout << ((pref[r] == pref[l-1]) ? "YES" : "NO") << "\n";
  }
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while (t--) testcase();

  return 0;
}
