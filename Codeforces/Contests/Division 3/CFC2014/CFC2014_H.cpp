/* https://codeforces.com/contest/2014/problem/H */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

struct query {
  int l, r, idx;
};

void testcase() {
  int n, q; cin >> n >> q;
  vi a(n);
  for (int &x : a) cin >> x;

  vector<query> queries(q);
  for (int i = 0; i < q; i++) {
    int l, r; cin >> l >> r;
    l--; r--;
    queries[i] = {l, r, i};
  }
  
  // Mo's Algorithm : n/sqrt(q).
  int block_size = max(1, (int)(n/sqrt(q)));
  ranges::sort(queries, [&](const query& qa, const query& qb) {
    int block_a = qa.l/block_size;
    int block_b = qb.l/block_size;
    if (block_a != block_b) return block_a < block_b;

    return (block_a & 1) ? (qa.r > qb.r) : (qa.r < qb.r);
  });

  // compress coordinates
  vi sa = a;
  ranges::sort(sa);
  for (int i = 0; i < n; i++) {
    a[i] = ranges::lower_bound(sa, a[i]) - sa.begin();
  }

  vector<uint8_t> unpaired(n, 0);
  int unpaired_cnt = 0;

  auto mo_add_remove = [&](int idx) {
    if (unpaired[a[idx]] == 1) {
      unpaired_cnt -= 1;
      unpaired[a[idx]] = 0;
    } 
    else {
      unpaired_cnt += 1;
      unpaired[a[idx]] = 1;
    }
  };

  vector<uint8_t> ans(q, 0);
  int cur_l = 0, cur_r = -1;
  for (const query& q : queries) {
    // Expand window
    while (cur_l > q.l) mo_add_remove(--cur_l);
    while (cur_r < q.r) mo_add_remove(++cur_r);

    // Shrink window
    while (cur_l < q.l) mo_add_remove(cur_l++);
    while (cur_r > q.r) mo_add_remove(cur_r--);

    ans[q.idx] = (unpaired_cnt == 0) ? 1 : 0;
  }

  for (int i = 0; i < q; i++) {
    cout << (ans[i] ? "YES" : "NO") << "\n";
  }
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while (t--) testcase();

  return 0;
}
