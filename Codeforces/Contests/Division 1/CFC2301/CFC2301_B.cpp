/* https://codeforces.com/contest/2301/problem/B */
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
  int n, m; cin >> n >> m;
  int x, y; cin >> x >> y;
  // If edge, then Alice
  
  if (x == 1 || x == n || y == 1 || y == m) {
    cout << "Alice" << "\n";
    return;
  }

  int to_eat = n*m-5;
  if (to_eat & 1) cout << "Alice\n";
  else cout << "Bob\n";
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while (t--) testcase();

  return 0;
}
