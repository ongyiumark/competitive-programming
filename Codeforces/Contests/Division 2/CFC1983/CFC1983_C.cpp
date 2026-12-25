/* https://codeforces.com/contest/1983/problem/C */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

void testcase() {
  int n; cin >> n;
  vector<vll> ar(3, vll(n+1));
  for (int k = 0; k < 3; k++) {
    for (int i = 1; i <= n; i++) {
      cin >> ar[k][i];
      ar[k][i] += ar[k][i-1];
    }
  }

  // S >= floor((tot+2)/3) 
  // S >= (tot+2)/3
  // 3S >= tot+2


  ll requirement = (ar[0][n] + 2)/3;
  array<int, 3> ord = {0, 1, 2};
  do {
    array<pair<int,int>, 3> ans;
    int cur = 0;
    bool ok = true;
    for (int step = 0; step < 3; step++) {
      int p = ord[step];
      int nxt = (step == 2) ? n : (int)(ranges::lower_bound(ar[p], ar[p][cur] + requirement) - ar[p].begin());
      if (nxt > n || ar[p][nxt] - ar[p][cur] < requirement) {
        ok = false;
        break;
      }
      ans[p] = {cur+1, nxt};
      cur = nxt;
    }
    
    if (ok) {
      for (int k = 0; k < 3; k++) {
        cout << ans[k].first << " " << ans[k].second << " \n"[k == 2];
      }
      return;
    }
  } while (ranges::next_permutation(ord).found);

  cout << -1 << "\n";
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while (t--) testcase();

  return 0;
}
