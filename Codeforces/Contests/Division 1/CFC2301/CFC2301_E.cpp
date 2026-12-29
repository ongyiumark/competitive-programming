/* https://codeforces.com/contest/2301/problem/E */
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
  vll a(n);
  for (ll &x : a) cin >> x;

  vector<vi> adj(n);
  for (int i = 0; i < m; i++) {
    int u, v; cin >> u >> v;
    u--; v--;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  // max (dist from max, neighbor time + 1)
  ll M = 0;
  for (int i = 0; i < n; i++) {
    M = max(M, a[i]);
  }

  vll days(n, INF);
  min_pq<pair<ll,ll>> pq;
  for (int i = 0; i < n; i++) {
    if (a[i] != M) continue;
    days[i] = 0;
    pq.push({days[i], i});
  }
  while (!pq.empty()) {
    auto [curr_d, u] = pq.top();
    pq.pop();
    if (days[u] < curr_d) continue;

    for (int &v : adj[u]) {
      if (days[v] > max(M-a[v], days[u]+1)) {
        days[v] = max(M-a[v], days[u]+1);
        pq.push({days[v], v});
      }
    }
  }

  ll ans = 0;
  for (int i = 0; i < n; i++) {
    ans = max(ans, days[i]);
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
