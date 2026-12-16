  /* https://codeforces.com/contest/2293/problem/C */
  #include <cassert>
  #include <cstdint>
  #include <iostream>
  #include <vector>
  #include <map>

  using namespace std;
  typedef int64_t ll;
  typedef long double ld;
  typedef vector<int> vi;
  typedef vector<ll> vll;

  void testcase() {
    int n; cin >> n;
    vector<ll> a(n);
    for (ll &x : a) cin >> x;

    vector<int> next_same(n);
    map<ll,int> last_pos;
    for (int i = n-1; i >= 0; i--) {
      if (last_pos.contains(a[i])) next_same[i] = last_pos[a[i]];
      else next_same[i] = n;

      last_pos[a[i]] = i;
    }

    vector<int> lg(n+1);
    lg[1] = 0;
    for (int i = 2; i <= n; i++) {
      lg[i] = lg[i/2]+1;
    }
    int max_k = lg[n]+1;
    vector<vector<int>> st(max_k, vector<int>(n));
    for (int i = 0; i < n; i++) st[0][i] = next_same[i];
    for (int k = 1; k < max_k; k++) {
      for (int i = 0; i + (1<<k) <= n; i++) {
        st[k][i] = min(st[k-1][i], st[k-1][i+ (1 << (k-1))]);
      }
    }
    
    auto range_min = [&st, &lg](int l, int r) {
      int k = lg[r-l+1];
      return min(st[k][l], st[k][r-(1<<k)+1]);
    };

    int ans = 0;
    for (int l = 0; l < n; l++) {
      int r = next_same[l];
      if (r == n) continue;

      // distinct digits from a[l+1] to a[r-1].
      // min(next_same[(l+1)...(r-1)]) >= r
      if (l+1 >= r-1) ans++;
      else if (range_min(l+1, r-1) >= r) ans++;

      // check next next
      r = next_same[next_same[l]];
      if (r == n) continue;
      if (l+1 >= r-1) ans++;
      else if (range_min(l+1, r-1) >= r) ans++;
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
