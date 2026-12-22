/* https://codeforces.com/contest/1985/problem/H1 */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <array>
#include <string>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

struct dsu {
  vi p;
  dsu (int n) : p(n, -1) {}
  int find(int x) { return (p[x] < 0) ? x : (p[x] = find(p[x])); }
  int size(int x) { return -p[find(x)]; }
  bool unite(int a, int b) {
    a = find(a); b = find(b);
    if (a == b) return false;
    if (p[a] < p[b]) swap(a, b);
    
    // b is bigger
    p[b] += p[a];
    p[a] = b;

    return true;
  }
};
array<int, 4> di = {-1, 1, 0, 0};
array<int, 4> dj = {0, 0, -1, 1};


void testcase() {
  int n, m; cin >> n >> m;

  auto coord_to_idx = [&](int i, int j) {
    return i*m+j;
  };

  vector<string> grid(n);
  for (string &s : grid) cin >> s;

  dsu components(n*m);
  // connect components
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      if (grid[i][j] == '.') continue;
      for (int k = 0; k < 4; k++) {
        int x = i + di[k];
        int y = j + dj[k];
        if (x < 0 || x >= n || y < 0 || y >= m) continue;
        if (grid[x][y] == '.') continue;

        components.unite(coord_to_idx(i, j), coord_to_idx(x, y));
      }
    }
  }

  vi seen(n*m, 0);
  int stamp = 0;
  auto try_add = [&](int x, int y) {
    int root = components.find(coord_to_idx(x, y));
    if (seen[root] != stamp) {
      seen[root] = stamp;
      return -components.p[root];
    }
    return 0;
  };

  int ans = 0;
  // row by row
  for (int i = 0; i < n; i++) {
    int component_size = 0;
    int cnt_blank = 0;
    ++stamp;

    for (int j = 0; j < m; j++) {
      if (grid[i][j] == '.') {
        cnt_blank++;
        if (i-1 >= 0 && grid[i-1][j] == '#') component_size += try_add(i-1, j);
        if (i+1 < n && grid[i+1][j] == '#') component_size += try_add(i+1, j);
        continue;
      }
      component_size += try_add(i, j);
    }

    ans = max(ans, component_size+cnt_blank);
  }
  
  // col by col
  for (int j = 0; j < m; j++) {
    int component_size = 0;
    int cnt_blank = 0;
    ++stamp;

    for (int i = 0; i < n; i++) {
      if (grid[i][j] == '.') {
        cnt_blank++;
        if (j-1 >= 0 && grid[i][j-1] == '#') component_size += try_add(i, j-1);
        if (j+1 < m && grid[i][j+1] == '#') component_size += try_add(i, j+1);
        continue;
      }
      component_size += try_add(i, j);
    }

    ans = max(ans, component_size+cnt_blank);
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
