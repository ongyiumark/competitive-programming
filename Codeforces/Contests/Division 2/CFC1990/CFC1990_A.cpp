/* https://codeforces.com/contest/1990/problem/A */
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
  int n; cin >> n;
  vi a(n);
  for (int &x : a) cin >> x;

  vi cnt(n+1);
  for (int &x : a) cnt[x]++;

  bool alice = false;
  for (int val = 1; val <= n; val++){
    if (cnt[val] == 0) continue;
    if (cnt[val] & 1) alice = true;
  }
  cout << (alice ? "YES\n" : "NO\n");
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while (t--) testcase();

  return 0;
}
