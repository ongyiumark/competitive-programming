/* https://codeforces.com/contest/1985/problem/A */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while (t--) {
    string a, b; cin >> a >> b;
    swap(a[0], b[0]);
    cout << a << " " << b << "\n";
  }

  return 0;
}
