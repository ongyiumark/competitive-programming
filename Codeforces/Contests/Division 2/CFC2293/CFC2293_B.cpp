/* https://codeforces.com/contest/2293/problem/B */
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
  int n, k; cin >> n >> k;
  // 1 -> 3 -> 6 -> .. (6 items)
  // Hypothesis: Only possible if n+1 >= k


  if (n+1 < k) cout << "NO\n";
  else {
    cout << "YES\n";
    cout << n+1 << "\n";
    cout << 1 << " ";
    ll x = 3;
    for (int i = 0; i < n; i++) {
      cout << x << " \n"[i==n-1];
      x = x*2;
    }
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
