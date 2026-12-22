/* https://codeforces.com/contest/1985/problem/D */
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
  int n, m; cin >> n >> m;
  vector<string> grid(n);
  for (string &s : grid) cin >> s;

  int l = 0, r = 0, u = 0, d = 0;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      if (grid[i][j] == '.') continue;

      if (l == 0) l = i+1;
      if (u == 0) u = j+1;

      r = i+1;
      d = j+1;
    }
  }

  cout << (l+r)/2 << " " << (u+d)/2 << "\n";
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while (t--) testcase();

  return 0;
}
