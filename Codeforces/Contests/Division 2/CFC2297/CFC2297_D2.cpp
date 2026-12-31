/* https://codeforces.com/contest/2297/problem/D2 */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <tuple>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

tuple<ll,ll,ll> ext_gcd(ll a, ll b) {
  if (b == 0) return {abs(a), (a < 0 ? -1 : 1), 0};

  auto [g, x1, y1] = ext_gcd(b, a%b);
  return {g, y1, x1 - (a/b) * y1};
}

void testcase() {
  ll n, m; cin >> n >> m;
  vll a(n);
  ll S = 0;
  for (ll &x : a) {
    cin >> x;
    S += x;
  }
  auto [g, x0, y0] = ext_gcd(n-1, m);
  ll r = (n*(m-1)-S)%g;
  ll T = n*(m-1) - r; // target sum
  
  // Solve for C in C(n-1) - km = T-S
  ll mult = (T-S)/g % m;
  ll C = x0 * mult % m;
  
  vll c(n);
  for (int i = 0; i < n; i++) {
    if (i == 0) c[i] = (a[i]+C-(m-1-r))%m;
    else c[i] = (a[i]+C-(m-1))%m;
    
    if (c[i] < 0) c[i] += m;
  }

  cout << T << "\n";
  for (int i = 0; i < n; i++) {
    cout << c[i] << " \n"[i == n-1];
  }
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while (t--) testcase();

  return 0;
}
