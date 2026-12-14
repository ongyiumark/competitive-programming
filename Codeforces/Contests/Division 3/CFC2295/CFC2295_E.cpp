/* https://codeforces.com/contest/2295/problem/E */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

void testcase() {
  int n; cin >> n;
  vector<int> x(n), y(n);
  // Edge from (x_i, y_i) to (x_j, y_j) if x_j <= x_i and y_j <= y_j.
  // Geometrically, edge to anything below and to the left.

  int max_x = 1, max_y = 1;
  for (int i = 0; i < n; i++) {
    cin >> x[i] >> y[i];
    max_x = max(x[i], max_x);
    max_y = max(y[i], max_y);
  }

  if (max_x > max_y) {
    swap(max_x, max_y);
    swap(x, y);
  }

  vector<vector<int>> ys_with_x(max_x+1, vector<int>());
  for (int i = 0; i < n; i++) {
    ys_with_x[x[i]].emplace_back(y[i]);
  }
  for (int xx = 1; xx <= max_x; xx++) {
    sort(ys_with_x[xx].begin(), ys_with_x[xx].end());
  }

  // dp[x_i][y_i] = maximum simple path length
  // dp[x_i][y_i] = max(dp[x_j][y_j] for all (x_j, y_j) s.t. x_j <= x_i and y_j <= y_i)+1
  vector<vector<int>> dp(max_x+1, vector<int>(max_y+1, 0));
  vector<vector<int>> dp_max(max_x+1, vector<int>(max_y+1, 0));
  int ans = 0;
  for (int i = 0; i < n; i++) {
    dp[x[i]][y[i]] = 1;
  }
  for (int x_1 = 1; x_1 <= max_x; x_1++) {
    if (ys_with_x[x_1].size() == 0) continue;

    int yy = 1;
    for (int y_1 : ys_with_x[x_1]) {
      int best = 0;
      // x_2 < x_1
      for (int x_2 = 1; x_2 < x_1; x_2++) {
        if (ys_with_x[x_2].size() == 0) continue;
        best = max(best, dp_max[x_2][y_1]);
      }

      while (yy <= y_1) {
        dp_max[x_1][yy] = max(dp_max[x_1][yy-1], dp_max[x_1][yy]);
        yy++;
      } 
      // x_2 = x_1
      best = max(best, dp_max[x_1][y_1]);

      dp_max[x_1][y_1] = dp[x_1][y_1] = best+1;
      ans = max(ans, dp[x_1][y_1]);
    }

    while (yy <= max_y) {
      dp_max[x_1][yy] = max(dp_max[x_1][yy], dp_max[x_1][yy-1]);
      yy++;
    }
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
