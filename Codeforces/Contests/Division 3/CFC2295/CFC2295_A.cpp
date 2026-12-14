/* https://codeforces.com/contest/2295/problem/A */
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
  vector<int> a(n);
  for (int &x : a) cin >> x;

  int ans = 16;
  for (int &x : a) {
    if (x % 3 == 2) continue;
    ans = min(ans, x);
  }
  cout << (ans == 16 ? -1 : ans) << "\n";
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
