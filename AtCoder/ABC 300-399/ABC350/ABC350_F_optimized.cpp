/* https://atcoder.jp/contests/abc350/tasks/abc350_f */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  string s; cin >> s;
  int n = s.size();
  
  vi match(n, -1), st;
  for (int i = 0; i < n; i++) {
    if (s[i] == '(') st.push_back(i);
    else if (s[i] == ')') {
      int j = st.back(); st.pop_back();
      match[j] = i; match[i] = j;
    }
  }

  auto dfs = [&](this auto&& self, int l, int r, int dir) -> void {
    for (int i = (dir == 1 ? l : r); l <= i && i <= r; i += dir) {
      if (s[i] == '(' || s[i] == ')') {
        int j = match[i];
        self(min(i,j) + 1, max(i,j)-1, -dir); // recurse in opposite direction
        i = j; // jump to match
      }
      else {
        cout << (char)(dir == -1 ? (s[i] ^ 32) : s[i]);
      }
    }
  };
  dfs(0, n-1, 1);
  cout << "\n";

  return 0;
}
