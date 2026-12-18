/* https://atcoder.jp/contests/abc350/tasks/abc350_e */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <map>
#include <iomanip>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

ld calc_cost(map<ll, ld> &memo, ll &a, ll &x, ll &y, ll n) {
  if (auto it = memo.find(n); it != memo.end()) return it->second;
  if (n == 0) return memo[n] = 0.0L;

  ld ans = 6.0L*y;
  for (ll i = 2; i <= 6; i++) ans += calc_cost(memo, a, x, y, n/i);
  ans /= 5.0L;

  ans = min(ans, x+calc_cost(memo, a, x, y, n/a));
  
  return memo[n] = ans;
}


int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  ll n, a, x, y;
  cin >> n >> a >> x >> y;

  /*
  cost(n) = min(
    x + cost(floor(n/a)),
    y + 1/6*sum_{i=1..n} cost(floor(n/i))
  )
  cost(n)-cost(n)/6 = y + 1/6*sum_{i=2...n} cost(floor(n/i))
  cost(n)*5/6 = y + 1/6*sum_{i=2...n} cost(floor(n/i))
  cost(n) = [6y + sum_{i=2...n} cost(floor(n/i))]/5
  */

  map<ll,ld> memo;
  cout << fixed << setprecision(15) << calc_cost(memo, a, x, y, n) << "\n";


  return 0;
}
