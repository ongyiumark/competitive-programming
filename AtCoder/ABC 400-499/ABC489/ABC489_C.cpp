/* https://atcoder.jp/contests/abc489/tasks/abc489_c */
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

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n, q; cin >> n >> q;
  vi l(n), r(n);
  for (int i = 0; i < n; i++) {
    cin >> l[i] >> r[i];
  }
  ranges::sort(l);
  ranges::sort(r);

  for (int i = 0; i < q; i++) {
    int a, b; cin >> a >> b;
    int left = ranges::upper_bound(r, a) - r.begin();
    int right = ranges::lower_bound(l, b) - l.begin();
    cout << left+n-right << "\n";
  }

  return 0;
}
