/* https://codeforces.com/contest/2293/problem/D */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

const ll M = 998'244'353;
const int MAXN = 6e5+5;
vector<ll> fact(MAXN), ifact(MAXN);

ll modpow(ll b, ll e) {
  ll ans = 1;
  while (e > 0) {
    if (e&1) ans = b*ans%M;
    b = b*b%M;
    e >>= 1;
  }
  return ans;
}

ll perm(ll n, ll k) {
  if (n < k) return 0;
  return fact[n]*ifact[n-k]%M;
}

ll comb(ll n, ll k) {
  if (n < k) return 0;
  return perm(n, k)*ifact[k]%M;
}

void testcase() {
  int n; cin >> n;
  vector<int> a(n);
  for (int &x : a) cin >> x;


  // All different: n! * n
  // All same: n! * 1
  // 1 pair, n-2 different: 2!(n-1)! * (n-1) + [n! - 2!*(n-1)!] * n
      // Suppose a_1 = a_2.
      // Contribution of a_1 & a_2 -> 2!*(1 * (n-1)C1* + 2 * (n-1)C2)
      // Contribution of other n-2 -> (n-2) * 1 * nC1

      // 2*(1*2C1 + 2*2C2) + 2C1 = 2*(2 + 2*1) + 6 = 14

      // 1 1 2 -> 2
      // 1 1 2 -> 2
      // 1 2 1 -> 3
      // 1 2 1 -> 3
      // 2 1 1 -> 2
      // 2 1 1 -> 2

  sort(a.begin(), a.end());
  vector<int> groups;
  int cnt = 1;
  for (int i = 1; i < n; i++) {
    if (a[i] == a[i-1]) cnt++;
    else {
      groups.push_back(cnt);
      cnt = 1;
    }
  }
  groups.push_back(cnt);


  sort(groups.begin(), groups.end());
  reverse(groups.begin(), groups.end());

  ll ans = 0;
  int sz = groups.size();
  for (int j = 0; j < sz; j++) {
    int curr_sz = groups[j];
    
    int rem = n - curr_sz;
    for (int cont = 1; cont <= curr_sz; cont++) {
      ll choose_space = comb(rem+1, cont)*fact[rem]%M;

      // group `curr_sz` into `cont` non-empty groups, and permute the `curr_sz` indices
      ll choose_groups = comb(curr_sz-1, cont-1)*fact[curr_sz]%M;

      ll res = choose_space*choose_groups%M;
      res = res*cont%M; // multiply by contribution
      
      ans = (ans + res)%M;
    }

  }
  cout << ans << "\n";

}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  fact[0] = 1;
  for (int i = 1; i < MAXN; i++) {
    fact[i] = i*fact[i-1]%M;
  }
  ifact[MAXN-1] = modpow(fact[MAXN-1], M-2);
  for (int i = MAXN-2; i >= 0; i--) {
    ifact[i] = (i+1)*ifact[i+1]%M;
  }

  int t; cin >> t;
  while (t--) {
    testcase();
  }
  return 0;
}
