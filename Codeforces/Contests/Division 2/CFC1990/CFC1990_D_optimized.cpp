/* https://codeforces.com/contest/1990/problem/D */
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
  vi a(n);
  for (int &x : a) cin >> x;

  int ans = 0;
  bool f12 = false, f34 = false;
  for (int &x : a) {
    if (!f12 && !f34) {
      if (x == 0) continue;
      ans++;
      if (x <= 2) f12 = true;
    }
    else if (f12) {
      f12 = false;
      if (x <= 2) continue;
      ans++;
      if (x <= 4) f34 = true;
    }
    else {
      f34 = false;
      if (x == 0) continue;
      ans++;
      if (x <= 4) f12 = true;
    }
  }

  cout << ans << "\n";
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while (t--) testcase();

  return 0;
}
