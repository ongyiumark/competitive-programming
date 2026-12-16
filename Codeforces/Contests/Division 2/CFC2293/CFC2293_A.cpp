/* https://codeforces.com/contest/2293/problem/A */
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
  string s; cin >> s;

  int ans = 0;
  char ch = s[0];
  int i = 1;
  while (i < n+1) {
    if (s[i] == ch) ans++;
    while(i < n+1 && s[i] == ch) i++;
    if (i >= n+1) break;

    ch = s[i++];
  }

  cout << ans << "\n";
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
