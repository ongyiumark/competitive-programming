/* https://codeforces.com/contest/2304/problem/B */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <string>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

void testcase() {
  string s; cin >> s;
  int n = s.size();
  if (s[n-1] == 'L') {
    cout << -1 << "\n";
    return;
  }

  ll ans = 1;
  for (int i = n-1; i >= 0; i--) {
    if (s[i] == 'S') ans += ans+1;
    else ans += 1;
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

