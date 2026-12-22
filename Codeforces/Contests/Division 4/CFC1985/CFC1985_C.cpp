/* https://codeforces.com/contest/1985/problem/C */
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

  // sum(a_1 ... a_i) = 2*max(a_1 .. a_i)
  vll pref_sum(n+1), pref_max(n+1);
  int cnt = 0;
  for (int i = 0; i < n; i++) {
    pref_sum[i+1] = pref_sum[i] + a[i];
    pref_max[i+1] = max(pref_max[i], a[i]);

    if (pref_sum[i+1] == 2*pref_max[i+1]) cnt++;
  }

  cout << cnt << "\n";
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while (t--) testcase();

  return 0;
}
