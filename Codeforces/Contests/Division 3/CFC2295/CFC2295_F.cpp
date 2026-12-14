/* https://codeforces.com/contest/2295/problem/F */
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

void testcase() {
  int n, m, S; cin >> n >> m >> S;
  S--;
  vector<int> h(n);
  for (int &hh : h) cin >> hh;

  vector<pair<int,int>> edges(m);
  for (auto &[u, v] : edges) {
    cin >> u >> v;
    u--; v--;
  }

  vector<vector<int>> adj(n);
  for (int i = 0; i < m; i++) {
    auto &[u, v] = edges[i];
    adj[u].emplace_back(v);
    adj[v].emplace_back(u);
  }

  for (int u = 0; u < n; u++) {
    sort(adj[u].begin(), adj[u].end(), [&h](int lv, int rv) {
      return h[lv] < h[rv];
    });
  }

  // (u, v) and (v, k) -> (u, k) if (h_k + h_v)/2 <= h_u; h_v <= h_u <= h_k;
  // If (a, b) is an edge and there exists c such that 
  //     h_a <= (h_a+h_b)/2 <= h_c <= h_b and (a, c) is an edge, 
  //     then (c, b) is a directed edge.

  // BFS with memory of prev height
  vector<int> dist(n, -1);
  vector<int> best_spring(n, -1);
  vector<int> idx(n, 0);
  queue<pair<int,int>> q, nq;
  q.push({-1, S});
  int level = 0;

  while (!q.empty()) {
    auto [prev_h, u] = q.front();
    q.pop();

    if (prev_h >= h[u]) {
      for (int i = idx[u]; i < adj[u].size(); i++) {
        int v = adj[u][i];
        if (h[v] <= 2*prev_h-h[u] && dist[v] == -1) {
          q.push({-1, v});
        }
        idx[u] = i;
        if (h[v] > 2*prev_h-h[u]) break;
      }
    }

    if (dist[u] == -1) {
      dist[u] = level;

      for (int v : adj[u]) {
        if (h[u] >= h[v] && best_spring[v] < h[u]) {
          best_spring[v] = h[u];
          nq.push({h[u], v});
        }
      }
    }

    if (q.empty()) {
      level++;
      swap(q, nq);
    }
  }

  for (int i = 0; i < n; i++) {
    cout << dist[i] << " \n"[i==n-1];
  }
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
