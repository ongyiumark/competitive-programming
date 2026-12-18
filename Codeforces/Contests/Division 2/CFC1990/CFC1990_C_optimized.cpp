/* https://codeforces.com/contest/1990/problem/C */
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

  auto apply_and_sum = [&]() {
    ll total = 0;
    vector<uint8_t> seen(n+1, 0);
    int mad = 0;
    for (int &x : a) {
      total += x;
      if (seen[x]) mad = max(mad, x);
      seen[x] = 1;
      x = mad;
    }
    return total;
  };

  ll S = apply_and_sum() + apply_and_sum();
  for (int i = 0; i < n; i++) S += 1LL*(n-i)*a[i];

  cout << S << "\n";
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
