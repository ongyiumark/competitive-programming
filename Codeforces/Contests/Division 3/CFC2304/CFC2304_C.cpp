/* https://codeforces.com/contest/2304/problem/C */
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
  ll n, s; cin >> n >> s;
  ll tri = n*(n+1)/2;
  if (tri > s) {
    cout << -1 << "\n";
    return;
  }

  ll req = s-tri;
  ll to_add = req/n;
  ll remainder = req%n;
  for (int i = 0; i < n; i++) {
    cout << (n-i)+to_add+(i < remainder) << " \n"[i==n-1]; 
  }
} 

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while (t--) testcase();

  return 0;
}

