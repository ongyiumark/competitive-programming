/* https://codeforces.com/contest/2297/problem/C */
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

  // mex = xor when n = 3, 7, 11, 15, ... ,3 + 4k

  // xor(n) = 0     if 0 (mod 4) or n == 1
  //        = n-1   if 1 (mod 4)
  //        = 1     if 2 (mod 4)
  //        = n     if 3 (mod 4)

  if ((n == 1) || (n == 2)) {
    cout << n << "\n";
    return;
  }

  int mod4 = n%4;
  if (mod4 == 3) cout << 0 << "\n"; // keep all elements
  else if (mod4 == 0) cout << 1 << "\n"; // remove 0
  else cout << 2 << "\n"; // remove 0 and (1 or n)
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
