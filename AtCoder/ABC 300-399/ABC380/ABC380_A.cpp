/* https://atcoder.jp/contests/abc380/tasks/abc380_a */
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

  string n; cin >> n;
  int one = 0, two = 0, three = 0;
  for (char &ch : n) {
    one += (ch == '1');
    two += (ch == '2');
    three += (ch == '3');
  }

  if (one == 1 && two == 2 && three == 3) cout << "Yes\n";
  else cout << "No\n";

  return 0;
}
