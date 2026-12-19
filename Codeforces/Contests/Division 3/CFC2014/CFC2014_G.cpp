/* https://codeforces.com/contest/2014/problem/G */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <algorithm>
#include <deque>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

void testcase() {
  int n, m, k; cin >> n >> m >> k;

  vi d(n), a(n);
  for (int i = 0; i < n; i++) {
    cin >> d[i] >> a[i];
  }

  vector<pair<int,int>> events;
  for (int i = 0; i < n; i++) {
    events.push_back({d[i], i+1});
    events.push_back({d[i]+k, -(i+1)});
  }
  ranges::sort(events);

  deque<int> dq; // active indices
  int curr_day = 1;
  ll ans = 0, pints = 0;
  for (auto [next_day, iraw] : events) { 
    ll days = next_day-curr_day;
    ans += min(days, pints/m);
    
    ll rem = days * m;
    while (!dq.empty() && rem > 0) {
      int idx = dq.back();
      ll to_drink = min(rem, (ll)a[idx]);
      a[idx] -= to_drink;
      rem -= to_drink;
      pints -= to_drink;

      if (a[idx] == 0) dq.pop_back();
    }

    if (iraw > 0) {
      int idx = iraw-1;
      dq.push_back(idx);
      pints += a[idx];
    }
    else {
      int idx = -iraw-1;
      if (!dq.empty() && dq.front() == idx) {
        pints -= a[idx];
        dq.pop_front();
      }
    }

    curr_day = next_day;
  }

  cout << ans << "\n";
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t; cin >> t;
  while (t--) testcase();

  return 0;
}
