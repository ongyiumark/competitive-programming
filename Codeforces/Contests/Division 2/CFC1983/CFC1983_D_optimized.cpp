/* https://codeforces.com/contest/1983/problem/D */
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

bool parity(const vector<int> &a) {
  int n = a.size();
  vector<int> sa = a;
  sort(sa.begin(), sa.end());
  vector<uint8_t> vis(n, 0);

  int cnt = n;
  for (int i = 0; i < n; i++) {
    if (vis[i]) continue;
    cnt--;

    for (int cur = i; !vis[cur]; ) {
      vis[cur] = 1;
      cur = lower_bound(sa.begin(), sa.end(), a[cur]) - sa.begin();
    }
  }
  return cnt & 1;
}

void testcase() {
  int n; cin >> n;
  vector<int> a(n), b(n);
  for (int &x : a) cin >> x;
  for (int &x : b) cin >> x;

  vector<int> sa = a, sb = b;
  sort(sa.begin(), sa.end());
  sort(sb.begin(), sb.end());

  if (sa != sb) { cout << "NO\n"; return; } 

  cout << (parity(a) == parity(b) ? "YES\n" : "NO\n");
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
