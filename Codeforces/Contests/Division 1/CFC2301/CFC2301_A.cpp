/* https://codeforces.com/contest/2301/problem/A */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <queue>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

template <class T>
using min_pq = priority_queue<T, vector<T>, greater<T>>;

constexpr ll INF = 4e18;

void testcase() {
  int n; cin >> n;
  vi a(n);
  for (int &x : a) cin >> x;
  vi seen(201);
  for (int &x : a) {
    for (int &y : a) {
      seen[x+y] = 1;
    }
  }

  int cnt_erased = 0;
  for (int &x : a) {
    cnt_erased += seen[x];
  }
  cout << cnt_erased << "\n";
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while (t--) testcase();

  return 0;
}
