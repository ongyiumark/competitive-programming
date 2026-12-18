/* https://codeforces.com/contest/1983/problem/D */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

struct Fenwick {
  int n;
  vector<int> tree;
  Fenwick(int _n) : tree(_n+1), n(_n) {}

  void update(int i, int v) {
    while (i <= n) {
      tree[i] += v;
      i += i & (-i);
    }
  }

  int query(int i) {
    int total = 0;
    while (i > 0) {
      total += tree[i];
      i -= i & (-i);
    }
    return total;
  }
};

ll count_inversions(const vector<int> &a) {
  int n = a.size();
  vector<int> b(n);
  for (int i = 0; i < n; i++) b[i] = a[i];
  sort(b.begin(), b.end());

  unordered_map<int,int> compress;
  for (int i = 0; i < n; i++) {
    compress[b[i]] = i+1;
  }

  Fenwick ft(n);

  ll cnt = 0;
  for (int i = 0; i < n; i++) {
    cnt += i-ft.query(compress[a[i]]);
    ft.update(compress[a[i]], 1);
  }
  return cnt;
}

void testcase() {
  int n; cin >> n;
  vector<int> a(n), b(n);
  for (int &x : a) cin >> x;
  for (int &x : b) cin >> x;

  ll a_cnt = count_inversions(a)%2;
  ll b_cnt = count_inversions(b)%2;

  sort(a.begin(), a.end());
  sort(b.begin(), b.end());

  bool valid = (a_cnt == b_cnt);
  for (int i = 0; i < n && valid; i++) {
    if (a[i] != b[i]) valid = false;
  }

  cout << (valid ? "YES\n" : "NO\n");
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
