/* https://codeforces.com/contest/2301/problem/C */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

template <class T>
using min_pq = priority_queue<T, vector<T>, greater<T>>;

constexpr ll INF = 4e18;

void testcase() {
  int n, k; cin >> n >> k;
  vi a(n);
  for (int &x : a) cin >> x;

  int max_bit = 20;

  vector<vi> groups;
  groups.push_back(a);
  for (int bit = max_bit; bit >= 0; bit--) {
    vector<vi> next_groups;
    for (vi &ar : groups) {
      vi zeros, ones;
      for (int &x : ar) {
        if ((x >> bit) & 1) ones.push_back(x);
        else zeros.push_back(x);
      }

      if ((int)zeros.size() >= k || (int)ones.size() >= k) {
        if ((int)zeros.size() >= k) next_groups.push_back(zeros);
        if ((int)ones.size() >= k) next_groups.push_back(ones);
      }
      else next_groups.push_back(ar);
    }
    groups = next_groups;
  }
  ll ans = INF;
  for (vi &ar : groups) {
    ll or_res = 0, and_res = ar[0];
    for (int &x : ar) {
      or_res |= x;
      and_res &= x;
    }
    ans = min(ans, or_res - and_res);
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
