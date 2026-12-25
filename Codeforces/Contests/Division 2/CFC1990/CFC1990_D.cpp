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

  int ans = n;
  /*
  <=2 <=4 ... <=4 <=2
  */

  vi next_less_two(n+1, n);
  for (int i = n-1; i >= 0; i--) {
    if (a[i] > 4 || a[i] == 0) next_less_two[i] = n;
    else if (a[i] > 2) next_less_two[i] = next_less_two[i+1];
    else next_less_two[i] = i;
  }

  int i = 0;
  while (i < n) {
    if (a[i] == 0) {
      ans--;
      i++;
      continue;
    }

    if (next_less_two[i] == i && next_less_two[i+1] < n && (next_less_two[i+1]-i) % 2 == 1) {
      ans--;
      i = next_less_two[i+1]+1;
    }
    else i++;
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
