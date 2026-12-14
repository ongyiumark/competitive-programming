/* https://atcoder.jp/contests/abc482/tasks/abc482_a */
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

  std::string s; cin >> s;
  int x = count(s.begin(), s.end(), 'o');
  cout << (x&1 ? "odd" : "even") << "\n";

  return 0;
}
