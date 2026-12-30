/* https://atcoder.jp/contests/abc350/tasks/abc350_c */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n; cin >> n;
  vi a(n+1), pos(n+1);
  for (int i = 1; i <= n; i++) {
    cin >> a[i];
    pos[a[i]] = i;
  }

  vector<pair<int,int>> ans;
  for (int i = 1; i < n; i++) {
    if (pos[i] == i) continue;

    ans.emplace_back(i, pos[i]);
    pos[a[i]] = pos[i];
    swap(a[i], a[pos[i]]);
    pos[i] = i;
  }

  int k = ans.size();
  cout << k << "\n";
  for (int i = 0; i < k; i++) {
    if (ans[i].first > ans[i].second) swap(ans[i].first, ans[i].second);
    cout << ans[i].first << " " << ans[i].second << "\n";
  }
  return 0;
}
