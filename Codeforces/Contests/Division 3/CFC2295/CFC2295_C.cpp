/* https://codeforces.com/contest/2295/problem/C */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

void testcase() {
  int n; ll x; cin >> n >> x;
  vector<ll> a(n);
  for (ll &aa : a) cin >> aa;

  vector<char> ans(n);
  ans[0] = '-';
  ll lo = a[0];
  bool valid = true;
  for (int i = 1; i < n; i++) {
    if (lo <= a[i]) {
      lo = max(lo, a[i]);
      ans[i] = '-';
    }
    else {
      if (lo > a[i]*x && lo > a[i]+x) {
        valid = false;
        break;
      }
      if (a[i]*x < lo) {
        lo = a[i] + x;
        ans[i] = '+';
        continue;
      }
      if (a[i]+x < lo) {
        lo = a[i] * x;
        ans[i] = '*';
        continue;
      }
      
      if (a[i]*x < a[i]+x) {
        lo = a[i]*x;
        ans[i] = '*';
      }
      else {
        lo = a[i]+x;
        ans[i] = '+';
      }
    }
  }

  if (valid) {
    for (char &ch : ans) cout << ch;
  }
  else {
    cout << -1;
  }

  cout << "\n";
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
