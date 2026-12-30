/* https://atcoder.jp/contests/abc350/tasks/abc350_a */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <string>
#include <format>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);
  string s; cin >> s;

  for (int i = 1; i < 350; i++) {
    if (i == 316) continue;
    string t = format("ABC{:03}", i);
    if (s == t) {
      cout << "Yes\n";
      return 0;
    }
  }
  cout << "No\n";

  return 0;
}
