/* https://codeforces.com/contest/2304/problem/G1 */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <array>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

constexpr ll INF = 4e18;

void testcase() {
  int n; cin >> n;
  for (int i = 0; i < n; i++) { int x; cin >> x; }
  vll b(n-2);
  for (ll &x : b) cin >> x;
  for (int i = 0; i < n - 2; i++) {
    if (llabs(b[i]) > 2*(n-1)) {
      cout << -1 << "\n";
      return;
    }
  }

  vll s(n);
  ll ds = 0;
  for (int i = 2; i < n; i++) {
    ds += b[i-2];
    s[i] = s[i-1] + ds; 
  }

  auto floor_div = [](ll a, ll b) {
    return a/b - (a % b != 0 && (a < 0)^(b < 0));
  };
  ll q = floor_div(-s[n-1],(n-1));
  array<ll, 2> choices = {(s[n-1] % (n-1) == 0) ? q-1 : q, q+1};

  vll p(n);
  vi seen(n+1);
  int stamp = 0;
  bool found = false;
  for (auto c : choices) {
    ++stamp;

    ll curr_min = INF;
    for (int i = 0; i < n; i++) curr_min = min(curr_min, s[i]+(i-1)*c);
    ll a = 1-curr_min;

    for (int i = 0; i < n; i++) {
      p[i] = s[i] + a + (i-1)*c;
      if (p[i] >= 1 && p[i] <= n) seen[p[i]] = stamp;
    }

    bool is_complete = true;
    for (int i = 1; i <= n; i++) {
      if (seen[i] != stamp) is_complete = false;
    }

    if (is_complete) {
      found = true;
      break;
    }
  }

  if (found) {
    for (int i = 0; i < n; i++) {
      cout << p[i] << " \n"[i == n-1];
    }
  }
  else {
    cout << -1 << "\n";
  }

}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while (t--) testcase();

  return 0;
}
