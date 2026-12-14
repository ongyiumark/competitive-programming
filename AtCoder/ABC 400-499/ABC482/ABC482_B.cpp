/* https://atcoder.jp/contests/abc482/tasks/abc482_b */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  std::vector<std::string> grid(5);
  for (std::string &row : grid) cin >> row;

  int ans = 5, cnt = 0;

  // check by row
  for (int i = 0; i < 5; i++) {
    cnt = 0;
    for (int j = 0; j < 5; j++) {
      if (grid[i][j] == '.') cnt++;
    }
    ans = min(ans, cnt);
  }

  // check by column
  for (int j = 0; j < 5; j++) {
    cnt = 0;
    for (int i = 0; i < 5; i++) {
      if (grid[i][j] == '.') cnt++;
    }
    ans = min(ans, cnt);
  }

  // check first diagonal
  cnt = 0;
  for (int i = 0; i < 5; i++) {
    if (grid[i][i] == '.') cnt++;
  }
  ans = min(ans, cnt);

  // check second diagonal
  cnt = 0;
  for (int i = 0; i < 5; i++) {
    if (grid[i][4-i] == '.') cnt++;
  }
  ans = min(ans, cnt);

  cout << ans << "\n";

  return 0;
}
