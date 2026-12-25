/* https://codeforces.com/contest/1990/problem/B */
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
  int n, x, y; cin >> n >> x >> y;
  vi a(n);
  // a[x-1] = a[x-2] = 1, a[x-3] = -1, a[x-4] = -1, and alternate
  
  for (int i = y-1; i <= x-1; i++) {
    a[i] = 1;
  }

  for (int i = y-2; i >= 0; i--) {
    a[i] = -a[i+1];
  }

  for (int i = x; i < n; i++) {
    a[i] = -a[i-1];
  }

  for (int i = 0; i < n; i++) {
    cout << a[i] << " \n"[i == n-1];
  }
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while (t--) testcase();

  return 0;
}
