/* https://atcoder.jp/contests/abc489/tasks/abc489_b */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <set>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n, m; cin >> n >> m;
  set<pair<int,int>> s;
  for (int i = 0; i < m; i++) {
    int a, b; cin >> a >> b;
    if (a > b) swap(a, b);
    s.insert({a, b});
  }
  cout << s.size() << "\n";

  return 0;
}
