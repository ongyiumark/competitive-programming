/* https://codeforces.com/contest/2295/problem/B */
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

void testcase() {
  int n; cin >> n;
  vector<pair<int,int>> p(n);
  for (int i = 0; i < n; i++) {
    cin >> p[i].first;
    p[i].second = i;
  }

  sort(p.begin(), p.end());
  reverse(p.begin(), p.end());

  int pos = 0;
  ll ans = 0;
  for (int i = 0; i < n; i++) {
    int npos = p[i].second;
    ans += (ll)abs(pos-npos);
    pos = npos;
  }

  cout << ans << "\n";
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
