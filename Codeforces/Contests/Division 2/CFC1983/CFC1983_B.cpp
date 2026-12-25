/* https://codeforces.com/contest/1983/problem/B */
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
  int n, m; cin >> n >> m;
  vector<vi> a(n, vi(m)), b(n, vi(m)), c(n, vi(m));
  for (int i = 0; i < n; i++) {
    string s; cin >> s;
    for (int j = 0; j < m; j++) {
      a[i][j] = s[j]-'0';
    }
  }
  for (int i = 0; i < n; i++) {
    string s; cin >> s;
    for (int j = 0; j < m; j++) {
      b[i][j] = s[j]-'0';
      c[i][j] = (a[i][j] - b[i][j] < 0) ? a[i][j] - b[i][j] + 3 : a[i][j] - b[i][j];
    }
  }
  
  bool valid = true;
  vi row_sum(n), col_sum(m);
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      row_sum[i] += c[i][j];
      col_sum[j] += c[i][j];
    }
  }

  for (int i = 0; i < n; i++) {
    row_sum[i] %= 3;
    if (row_sum[i] != 0) valid = false;
  }
  for (int j = 0; j < m; j++) {
    col_sum[j] %= 3;
    if (col_sum[j] != 0) valid = false;
  } 
  cout << (valid ? "YES" : "NO") << "\n";
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while (t--) testcase();

  return 0;
}
