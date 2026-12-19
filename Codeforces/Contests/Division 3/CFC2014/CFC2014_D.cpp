/* https://codeforces.com/contest/2014/problem/D */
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
  int n, d, k; cin >> n >> d >> k;
  vi l(k), r(k);
  for (int i = 0; i < k; i++) {
    cin >> l[i] >> r[i];
    l[i]--; r[i]--;
  }

  vector<int> s(n), e(n);
  for (int i = 0; i < k; i++) {
    s[l[i]]++;
    e[r[i]]++;
  }
  for (int i = 1; i < n; i++) {
    s[i] += s[i-1];
    e[i] += e[i-1];
  }

  int min_idx = -1, curr_min = k+1;
  int max_idx = -1, curr_max = -1;

  for (int i = 0; i + d - 1 < n; i++) {
    int a = i, b = i+d-1;
    // started 0...b less ended 0...a-1
    int res = s[b] - (a > 0 ? e[a-1] : 0);
    if (curr_max < res) {
      curr_max = res;
      max_idx = i;
    }
    if (curr_min > res) {
      curr_min = res;
      min_idx = i;
    }
  }

  cout << max_idx+1 << " " << min_idx+1 << "\n";
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while (t--) testcase();

  return 0;
}
