/* https://codeforces.com/contest/2297/problem/A */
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
  int n; ll x; cin >> n >> x;
  vector<ll> a(n);
  for (ll &aa : a) cin >> aa;

  vector<ll> pref_max(n), pref_sum(n);
  pref_max[0] = a[0];
  pref_sum[0] = pref_max[0];
  for (int i = 1; i < n; i++) {
    pref_max[i] = max(pref_max[i-1], a[i]);
    pref_sum[i] = pref_sum[i-1] + pref_max[i];
  }

  for (int i = 0; i < n; i++) {
    // start
    ll ans_1 = x;
    for (int j = 0; j <= i; j++) {
      ans_1 += max(pref_max[j], x);
    }

    // end
    ll ans_2 = pref_sum[i] + max(pref_max[i], x);

    cout << max(ans_1, ans_2) << " \n"[i == n-1];
  }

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
