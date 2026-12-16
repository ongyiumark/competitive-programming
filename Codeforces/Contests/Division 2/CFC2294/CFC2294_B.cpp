/* https://codeforces.com/contest/2294/problem/B */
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
  ll x, k; cin >> x >> k;

  // a + b + c = k
  // 3a + 2b + c = x
  // If a + b < c-1, then c would be forced to be consecutive. Thus, a + b >= c-1
  //    a + b >= c-1      
  //    b + c >= a-1
  //    a + c >= b-1

  // 2a = x-k-b
  // c = k-a-b
  
  // x-k-b >= 0
  // b <= x-k

  // k-a-b >= 0
  // b <= k-a
  // 2b <= 2k-2a
  // 2b <= 2k-(x-k-b)
  // 2b <= 2k-x+k+b
  // b <= 3k-x

  // a + b <= k
  // 2a + 2b <= 2k
  // x-k-b + 2b <= 2k
  // b <= 3k-x

  // 3a + 2b <= x
  // 6a + 4b <= 2x
  // 3x-3k-3b + 4b <= 2x
  // b <= 3k-x

  // a + b >= c-1
  // a + b >= k-a-b - 1
  // 2a + 2b >= k - 1
  // x-k-b + 2b >= k - 1
  // b >= 2k-x-1

  // a + c >= b-1
  // a + k-a-b >= b-1
  // k-b >= b-1
  // 2b <= k+1
  // b <= (k+1)/2

  // b + c >= a-1
  // b + k-a-b >= a-1
  // k >= 2a - 1
  // k >= x-k-b -1
  // b >= x-2k-1
  if (x-k < 0) {
    cout << "NO\n";
    return;
  }

  bool valid = false;
  for (ll b = max(x-2*k-1, 2*k-x-1); b <= min({(k+1)/2, 3*k-x, x-k}); b++) {
    if ((x-k-b) % 2 != 0) continue;
    valid = true;
    if (valid) break;
  }
  if (valid) cout << "YES\n";
  else cout << "NO\n";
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
