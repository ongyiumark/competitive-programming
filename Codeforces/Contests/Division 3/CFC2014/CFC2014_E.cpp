/* https://codeforces.com/contest/2014/problem/E */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <queue>
#include <array>
#include <tuple>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

template <class T>
using min_pq = priority_queue<T, vector<T>, greater<T>>;

const ll INF = 4e18;

void testcase() {
  int n, m, h; cin >> n >> m >> h;
  vector<uint8_t> has_horse(n, 0);
  for (int i = 0; i < h; i++) {
    int x; cin >> x;
    x--;
    has_horse[x] = 1;
  }

  vector<vector<pair<int,ll>>> adj(n);
  for (int i = 0; i < m; i++) {
    int u, v; ll w;
    cin >> u >> v >> w;
    u--; v--;
    
    adj[u].push_back({v, w});
    adj[v].push_back({u, w});
  }

  // dijkstra
  auto dijkstra = [&](int s) {
    min_pq<tuple<ll, int, int>> pq;
    vector<array<ll, 2>> d(n, {INF, INF});
    d[s][has_horse[s]] = 0;
    pq.push({d[s][has_horse[s]], s, has_horse[s]});

    while (!pq.empty()) {
      auto [du, u, uhorse] = pq.top();
      pq.pop();

      if (du > d[u][uhorse]) continue;

      for (auto &[v, w] : adj[u]) {
        ll effective_w = w;
        if (uhorse) effective_w /= 2;

        uint8_t vhorse = (uhorse | has_horse[v]);
        if (du + effective_w < d[v][vhorse]) {
          d[v][vhorse] = du + effective_w;
          pq.push({d[v][vhorse], v, vhorse});
        }
      }
    }

    return d;
  };
  
  auto d_market = dijkstra(0);
  auto d_oak = dijkstra(n-1);

  ll ans = INF;
  for (int u = 0; u < n; u++) {
    ll from_market = min(d_market[u][0], d_market[u][1]);
    ll from_oak = min(d_oak[u][0], d_oak[u][1]);
    ans = min(ans, max(from_market, from_oak));
  }
  
  bool valid = (ans < INF);
  cout << (valid ? ans : -1LL) << "\n";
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
