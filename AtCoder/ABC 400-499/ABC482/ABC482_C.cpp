/* https://atcoder.jp/contests/abc482/tasks/abc482_c */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int h, w, n, q;
  cin >> h >> w >> n >> q;
  std::vector<int> r(n), c(n);
  std::vector<int> coords;
  for (int i = 0; i < n; i++) {
    cin >> r[i] >> c[i];
    coords.push_back(r[i]);
    coords.push_back(c[i]);
  }

  std::vector<int> t(q), a(q), b(q);
  for (int i = 0; i < q; i++) {
    cin >> t[i] >> a[i] >> b[i];
    coords.push_back(a[i]);
    coords.push_back(b[i]);
  }

  // coordinate compression
  std::sort(coords.begin(), coords.end());
  coords.erase(std::unique(coords.begin(), coords.end()), coords.end());
  std::unordered_map<int, int> coord_map;
  int sz = coords.size();
  for (int i = 0; i < sz; i++) {
    coord_map[coords[i]] = i;
  }

  // prefix sum
  std::vector<int> rows(sz, 0);
  std::vector<int> cols(sz, 0);
  for (int i = 0; i < n; i++) {
    rows[coord_map[r[i]]]++;
    cols[coord_map[c[i]]]++;
  }

  for (int i = 1; i < sz; i++) {
    rows[i] += rows[i - 1];
    cols[i] += cols[i - 1];
  }
  
  for (int i = 0; i < q; i++) {
    int a_idx = coord_map[a[i]];
    int b_idx = coord_map[b[i]];
    if (t[i] == 1) cout << rows[b_idx] - (a_idx > 0 ? rows[a_idx - 1] : 0) << "\n";
    else cout << cols[b_idx] - (a_idx > 0 ? cols[a_idx - 1] : 0) << "\n";
  }
  return 0;
}
