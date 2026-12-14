/* https://atcoder.jp/contests/abc482/tasks/abc482_d */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <functional>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n; cin >> n;
  std::vector<int> x(n);
  for (int i = 0; i < n; i++) cin >> x[i];

  for (int k = 0; k < n; k++) {
    if (k == 0 || k == n-1) {
      cout << (x[n-1]-x[0])/2 << "\n";
    }
    else {
      // left first
      int left_pos = (x[k] + x[k-1])/2;
      int left_time = (x[k] - x[k-1])/2;
      int left_ans = left_time + max((x[n-1]-left_time-left_pos)/2, (left_pos-x[0]-left_time)/2);
      
      // right first
      int right_pos = (x[k] + x[k+1])/2;
      int right_time = (x[k+1] - x[k])/2;
      int right_ans = right_time + max((x[n-1]-right_time-right_pos)/2, (right_pos-x[0]-right_time)/2);
      cout << min(left_ans, right_ans) << "\n";
    }
  }
  return 0;
}
