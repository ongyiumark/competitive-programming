/* https://codeforces.com/contest/2304/problem/D */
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
  int n, k; cin >> n >> k;
  string s; cin >> s;
  
  int last_l = -1;
  for (int i = 0; i < n; i++) {
    if (s[i] == 'l') last_l = i;
  }

  int ans = 0;
  int cnt_o = (s[0] == 'o' ? 1 : 0);

  for (int i = 1; i < n-1; i++) {
    int cost_w = (s[i] == 'w' ? 0 : 1);
    int cost_l = (last_l > i ? 0 : 1);
    int rem = k - cost_w - cost_l;

    if (rem >= 0) {
      int num_o = min(i, cnt_o + rem);
      if (num_o >= 1) ans = max(ans, num_o + 2);
    }

    if (s[i] == 'o') cnt_o++;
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

