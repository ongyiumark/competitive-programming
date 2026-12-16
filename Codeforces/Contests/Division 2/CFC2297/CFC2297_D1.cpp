/* https://codeforces.com/contest/2297/problem/D1 */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

ll gcd(ll a, ll b) {
  if (b == 0) return a;
  return gcd(b, a%b);
}

void testcase() {
  ll n, m; cin >> n >> m;
  vector<ll> a(n);
  for (ll &aa : a) cin >> aa;

  if (n == 1) {
    cout << a[0] << "\n";
    return;
  }

  ll total = 0;
  for (int i = 0; i < n; i++) total += a[i];
  
  ll g = gcd(n-1, m);
  cout << n*(m-1) - ((n*(m-1)-total)%g) << "\n";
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
