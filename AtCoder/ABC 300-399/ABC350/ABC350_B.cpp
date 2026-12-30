/* https://atcoder.jp/contests/abc350/tasks/abc350_b */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n, q; cin >> n >> q;
  vector<uint8_t> hole(n+1, 1);
  while(q--) {
    int x; cin >> x;
    hole[x] = 1 - hole[x];
  }

  int ans = 0;
  for (int i = 1; i <= n; i++) {
    ans += hole[i];
  }
  cout << ans << "\n";
  
  return 0;
}
