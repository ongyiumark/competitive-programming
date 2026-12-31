/* https://atcoder.jp/contests/abc380/tasks/abc380_d */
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

  string s; cin >> s;
  int n = s.size();
  int q; cin >> q;
  while (q--) {
    ll k; cin >> k; k--;
    char c = s[k%n];
    if (popcount((uint64_t)(k/n)) & 1) c ^= 32;
    cout << c << " \n"[q == 0];
  }

  return 0;
}
