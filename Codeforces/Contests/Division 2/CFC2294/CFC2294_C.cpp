/* https://codeforces.com/contest/2294/problem/C */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <map>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

void testcase() {
  int n; cin >> n;
  vector<ll> a(n), pa(n);
  for (ll &aa : a) cin >> aa;

  pa[0] = a[0];
  for (int i = 1; i < n; i++) pa[i] = pa[i-1] + a[i];

  // 0 <= l < r < n-1 such that (pa[n-1]-pa[r]) * pa[l] = (pa[r]-pa[l])
  //    pa[n-1] * pa[l] = pa[l]*pa[r] + pa[r] - pa[l]
  //    pa[n-1] * pa[l] + pa[l] = pa[l]*pa[r] + pa[r]
  //    (pa[n-1] + 1) * pa[l] = (pa[l] + 1) * pa[r]
  //    (pa[n-1] + 1) * pa[l] / (pa[l] + 1) = pa[r]

  //    If pa[l] = -1
  //    -pa[n-1] = -pa[r] + pa[r] - (-1)
  //    pa[n-1] = -1
  //    -> Any pa[r] satisfies the equation

  // 3 1 4 2
  // 3 4 8 10
  map<ll, int> cnt;
  ll ans = 0;
  for (int l = 0; l < n-1; l++) {
    ans += cnt[pa[l]];

    if (pa[l] == -1) {
      if (pa[n-1] == -1) ans += n-2-l;
      continue;
    }
    ll num = (pa[n-1]+1) * pa[l];
    if (num % (pa[l] + 1) != 0) continue;
    ll val = num / (pa[l]+1);
    cnt[val]++;
  }
  cout << ans << "\n";
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while(t--) {
    testcase();
  }


  return 0;
}
