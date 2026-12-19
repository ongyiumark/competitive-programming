/* https://codeforces.com/contest/2014/problem/B */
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
  int n, k; cin >> n >> k;
  // i**i is even iff i is even
  // Check if sum([n-k+1 ... n]) is even
  auto count_odd = [](int m) {
    if (m <= 0) return 0;
    return (m+1)/2;
  };
  int odd_cnt = count_odd(n) - count_odd(n-k);

  cout << (odd_cnt % 2 == 0 ? "YES" : "NO") << "\n";
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while (t--) testcase();

  return 0;
}
