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
    ll base = n;
    while (base <= k) base <<= 1LL;
    int parity = 0;
    while (base != n) {
      if (k >= base/2) {
        k -= base/2;
        parity = 1-parity;
      } 
      base >>= 1LL; 
    }

    if (parity == 1) {
      // lowercase
      if (s[k] >= 'a') cout << (char)(s[k]-'a'+'A');
      else cout << (char)(s[k]-'A'+'a');
    }
    else cout << s[k];
    cout << " \n"[q == 0];
  }

  return 0;
}
