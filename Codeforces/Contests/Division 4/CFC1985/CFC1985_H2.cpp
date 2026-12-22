/* https://codeforces.com/contest/1985/problem/H2 */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <string>
#include <array>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

struct dsu {
  vi p, l, r, u, d;
  dsu (int n, int m) : p(n*m, -1), l(n*m), r(n*m), u(n*m), d(n*m) {
    for (int idx = 0; idx < n*m; idx++) {
      int i = idx/m;
      int j = idx%m;

      l[idx] = r[idx] = j;
      u[idx] = d[idx] = i;
    }
  }
  int find(int x) { return (p[x] < 0) ? x : (p[x] = find(p[x])); }
  int size(int x) { return -p[find(x)]; }
  bool unite(int a, int b) {
    a = find(a); b = find(b);
    if (a == b) return false;
    if (p[a] < p[b]) swap(a, b);
    
    // b is bigger
    p[b] += p[a];
    l[b] = min(l[b], l[a]);
    r[b] = max(r[b], r[a]);
    u[b] = min(u[b], u[a]);
    d[b] = max(d[b], d[a]);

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

  dsu components(n, m);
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

  vi blank_in_row(n), blank_in_col(m);
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      blank_in_row[i] += (grid[i][j] == '.');
      blank_in_col[j] += (grid[i][j] == '.');
    }
  }

  vi component_size((n+1)*(m+1), 0);
  auto range_add = [&](int x1, int y1, int x2, int y2, int val) {
    component_size[x1*(m+1) + y1] += val;
    component_size[x1*(m+1) + y2+1] -= val;
    component_size[(x2+1)*(m+1) + y1] -= val;
    component_size[(x2+1)*(m+1) + y2+1] += val;
  };

  for (int idx = 0; idx < n*m; idx++) {
    if (components.p[idx] >= 0) continue; // non-root
    int i = idx/m, j = idx%m;
    if (grid[i][j] == '.') continue;
    int sz = -components.p[idx];

    int l = max(0, components.l[idx]-1);
    int r = min(m-1, components.r[idx]+1);
    int u = max(0, components.u[idx]-1);
    int d = min(n-1, components.d[idx]+1);

    range_add(0, l, n-1, r, sz);
    range_add(u, 0, d, m-1, sz);
    range_add(u, l, d, r, -sz);
  }

  for (int i = 0; i < n; i++)
    for (int j = 1; j < m; j++)
      component_size[i*(m+1) + j] += component_size[i*(m+1) + j-1];

  for (int i = 1; i < n; i++)
    for (int j = 0; j < m; j++) 
      component_size[i*(m+1) + j] += component_size[(i-1)*(m+1) + j];

  int ans = 0;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      int blank_for_cell = blank_in_row[i] + blank_in_col[j] - (grid[i][j] == '.');
      ans = max(ans, component_size[i*(m+1) + j] + blank_for_cell);
    }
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
