/* https://atcoder.jp/contests/abc380/tasks/abc380_c */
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
  int n, k; cin >> n >> k;
  string s; cin >> s;

  int k1_end_pos = 0;
  int block_cnt = 0;
  int i = 0;
  while (i < n) {
    if (s[i] == '1') block_cnt++;
    int start = i;
    while (i+1 < n && s[i+1] == s[i]) i++;
    int sz = i - start + 1;
    if (block_cnt == k-1 && s[i] == '1') k1_end_pos = i+1;
    if (block_cnt == k && s[i] == '1') {
      for (int j = 0; j < sz; j++) {
        s[start+j] = '0';
        s[k1_end_pos+j] = '1';
      }
    }
    i++;
  }

  cout << s << "\n";
  return 0;
}
