/* https://codeforces.com/contest/2014/problem/A */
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
  vi a(n);
  for (int &x : a) cin >> x;
  int gold = 0, cnt = 0;
  for (int &x : a) {
    if (x >= k) gold += x;
    else if (gold > 0 && x == 0) {
      cnt++;
      gold--;
    }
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
