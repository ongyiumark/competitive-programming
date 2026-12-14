/* https://codeforces.com/contest/2295/problem/D */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

struct counter {
  ll cL, cR, cU, cD;
};

void add(counter &c, char ch) {
  if (ch == 'L') c.cL++;
  else if (ch == 'R') c.cR++;
  else if (ch == 'U') c.cU++;
  else c.cD++;
}

void testcase() {
  int n; cin >> n;
  string s; cin >> s;
  
  // Hypothesis: only passes through when LR, RL, UD, DU
  // LUR: (-1, 0) -> (-1, 2) -> (3, 2)
  // LRRLR: (-1, 0) -> (1, 0) -> (5, 0) -> (-3, 0) -> (13, 0)
  //        0           1         0         2         2

  bool isLR = ((s[0] == 'L')||(s[0] == 'R'));
  counter c{0};
  add(c, s[0]);
  

  ll ans = 0;
  for (int i = 1; i < n; i++) {
    if (isLR) {
      if ((s[i] == 'L')||(s[i] == 'R')) {
        if (s[i] != s[i-1]) ans += c.cL + c.cR;
      }
      else {
        c.cL = c.cR = 0;
        isLR = !isLR;
      }
    }
    else {
      if ((s[i] == 'U')||(s[i] == 'D')) {
        if (s[i] != s[i-1]) ans += c.cD + c.cU;
      }
      else {
        c.cU = c.cD = 0;
        isLR = !isLR;
      }
    }
    add(c, s[i]);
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
