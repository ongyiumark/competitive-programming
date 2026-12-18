/* https://codeforces.com/contest/1990/problem/C */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

void apply(vector<int> &a) {
  int n = a.size();

  vector<int> b(n);
  vector<bool> seen(n+1);
  int mad = 0;
  for (int i = 0; i < n; i++) {
    if (seen[a[i]]) mad = max(mad, a[i]);

    b[i] = mad;
    seen[a[i]] = true;
  }

  for (int i = 0; i < n; i++) a[i] = b[i];
}

void testcase() {
  int n; cin >> n;
  vector<int> a(n);
  for (int &aa : a) cin >> aa;

  ll S = 0;
  for (int i = 0; i < n; i++) S += a[i];
  apply(a); // makes it non-decreasing
  for (int i = 0; i < n; i++) S += a[i];
  apply(a); // removes one-offs

  vector<ll> pa(n);
  pa[0] = a[0];
  for (int i = 1; i < n; i++) pa[i] = pa[i-1] + a[i];
  for (int i = 0; i < n; i++) S += pa[i];

  cout << S << "\n";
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
