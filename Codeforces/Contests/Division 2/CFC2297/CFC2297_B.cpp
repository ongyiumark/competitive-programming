/* https://codeforces.com/contest/2297/problem/B */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

int fastpow(int b, int e) {
  int ans = 1;
  while (e > 0) {
    if (e&1) ans = ans*b;
    b = b*b;
    e >>= 1;
  }
  return ans;
}

void testcase() {
  int a, b; cin >> a >> b;
  // divisor of a not in b
  // divisor of b not in a
  if (a == b) {
    cout << -1 << "\n";
    return;
  }

  vector<int> aprimes, bprimes;
  unordered_map<int,int> afact, bfact;
  for (int i = 2; i * i <= a; i++) {
    if (a % i == 0) aprimes.push_back(i);
    while (a % i == 0) {
      afact[i]++;
      a /= i;
    }
  }
  if (a > 1) {
    aprimes.push_back(a);
    afact[a]++;
  }

  for (int i = 2; i * i <= b; i++) {
    if (b % i == 0) bprimes.push_back(i);
    while (b % i == 0) {
      bfact[i]++;
      b /= i;
    }
  }
  if (b > 1) {
    bprimes.push_back(b);
    bfact[b]++;
  }

  int ans = 1e9+1;
  for (int p : aprimes) {
    if (afact[p] > bfact[p]) ans = min(ans, fastpow(p, bfact[p]+1));
  }
  for (int p : bprimes) {
    if (bfact[p] > afact[p]) ans = min(ans, fastpow(p, afact[p]+1));
  }
  cout << ans << "\n";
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
