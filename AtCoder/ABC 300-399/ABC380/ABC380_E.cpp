/* https://atcoder.jp/contests/abc380/tasks/abc380_e */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <numeric>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;


struct dsu {
  int n;
  vector<int> p, l, r;
  dsu (int _n) : n(_n), p(_n, -1), l(_n), r(_n) {
    ranges::iota(l, 0);
    ranges::iota(r, 0);
  }
  int find(int x) { return p[x] < 0 ? x : p[x] = find(p[x]); }
  int size(int x) { return -p[find(x)]; }
  int left(int x) { return l[find(x)]; }
  int right(int x) { return r[find(x)]; }
  bool unite(int a, int b) {
    a = find(a); b = find(b);
    if (a == b) return false;
    if (p[a] > p[b]) swap(a, b);

    p[a] += p[b];
    l[a] = min(l[a], l[b]);
    r[a] = max(r[a], r[b]);

    p[b] = a;

    return true;
  }
};

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n, q; cin >> n >> q;
  dsu dsets(n);
  vector<int> colors(n), cnts(n, 1);
  ranges::iota(colors, 0);

  while (q--) {
    int t; cin >> t;
    if (t == 1) {
      int x, c; cin >> x >> c;
      x--; c--;

      int p = dsets.find(x);
      cnts[colors[p]] -= dsets.size(p);
      colors[p] = c;
      cnts[colors[p]] += dsets.size(p);

      int l = dsets.left(p)-1;
      int r = dsets.right(p)+1;

      if (l >= 0) {
        int pl = dsets.find(l);
        if (colors[pl] == c) dsets.unite(p, pl);
      }

      if (r < n) {
        int pr = dsets.find(r);
        if (colors[pr] == c) dsets.unite(p, pr);
      }
    }
    else {
      int c; cin >> c;
      c--;

      cout << cnts[c] << "\n";
    }
  }

  return 0;
}
