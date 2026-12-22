/* https://codeforces.com/contest/1985/problem/B */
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
  
  int t; cin >> t;
  while (t--) {
    // kx <= n;
    // k = floor(n/x)
    int n; cin >> n;
    int ans = -1;
    int best_val = 0;
    for (int x = 2; x <= n; x++) {
      int k = n/x;
      int total = k*(k+1)/2 * x;
      if (best_val < total) {
        best_val = total;
        ans = x;
      }
    }

    cout << ans << "\n";
  }

  return 0;
}
