/* https://atcoder.jp/contests/abc380/tasks/abc380_b */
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

  string s; cin >> s;
  vi a;
  int m = s.size();
  int cnt = 0;
  for (int i = 1; i < m; i++) {
    if (s[i] == '|') {
      a.push_back(cnt);
      cnt = 0;
    }
    else cnt++;
  }

  int n = a.size();
  for (int i = 0; i < n; i++) {
    cout << a[i] << " \n"[i == n-1];
  }

  return 0;
}
