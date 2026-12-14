/* https://codeforces.com/contest/2295/problem/F */
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace std;
typedef int64_t ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;

const ll M = 1'000'000'007;
const ll MAX_N = 1e7+5;

vector<int> primes;
vector<bool> is_composite(MAX_N);
vector<int> phi(MAX_N);
void linear_sieve(int n) {
  phi[1] = 1;
  for (int i = 2; i < n; i++) {
    if (!is_composite[i]) {
      primes.push_back(i);
      phi[i] = i - 1;
    }
    for (int j = 0; j < primes.size() && i * primes[j] < n; j++) {
      is_composite[i*primes[j]] = true;
      if (i % primes[j] == 0) {
        // primes[j] divides i
        phi[i*primes[j]] = phi[i] * primes[j]; 
        break;
      }
      
      phi[i * primes[j]] = phi[i] * phi[primes[j]]; // i and primes[j] are coprimes
    }
  }
}



void testcase() {
  int n; cin >> n;
  // sum_{1<=x,y,z<=n} gcd(x+y, y+z, x+z)
  // sum_{1<=x,y,z<=n} sum_{d|gcd(x+y,y+z,x+z)} phi(d)
  // sum_{1<=d<=2n} phi(d) sum_{1<=x,y,z<=n} [d|(x+y)] [d|(y+z)] [d|(x+z)]
  //    d | 2x = (x+y)+(x+z)-(y+z)
  //    d | 2y = (x+y)+(y+z)-(x+z)
  //    d | 2z = (y+z)+(x+z)-(x+y)
  // 
  // If d is odd, then d | 2x, 2y, 2z iff d | x, y, z. So, the number of triples are floor(n/d)^3
  // If d = 2k is even, then 2k | 2x, 2y, 2z implies k | x, y, z.
  //    Let x = ak, y = bk, z = ck
  //    2k | k(a+b), k(b+c), k(a+c) iff 2 | (a+b), (b+c), (c+d)
  //      iff a, b, c have the same parity.
  //    
  //    If a, b, c are all even, then a, b, c are the even multiples of k.
  //      For each variable, floor(n/(2k))
  //    If a, b, c are all odd, then a, b, c are the odd multiples of k.
  //      For each variable, floor(n/k) - floor(n/2k) = floor((n+k)/(2k))

  // sum_{1<=d<=2n, d is odd} phi(d) floor(n/d)^3
  // + sum_{1<=k<=n} phi(2k) (floor(n/(2k))^3 + floor((n+k)/(2k))^3)
  // 
  // sum_{1<=d<=n} phi(d) floor(n/d)^3 + sum_{1<=k<=n} phi(2k) floor((n+k)/(2k))^3
  ll ans = 0;

  // First half: sum_{1<=d<=n} phi(d) floor(n/d)^3
  ll sum_1 = 0;
  for (int d = 1; d <= n; d++) {
    ll x = n/d;
    ll prod = x*x%M*x%M;
    sum_1 = (sum_1 + phi[d]*prod%M)%M;
  }

  // Second half: sum_{1<=k<=n} phi(2k) floor((n+k)/(2k))^3
  ll sum_2 = 0;
  for (int k = 1; k <= n; k++) {
    ll x = (n+k)/(2*k);
    ll prod = x*x%M*x%M;
    sum_2 = (sum_2 + phi[2*k]*prod%M)%M;
  }

  ans = (sum_1 + sum_2)%M;
  cout << ans << "\n";
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);
  linear_sieve(MAX_N);

  int t; cin >> t;
  while (t--) {
    testcase();
  }  

  return 0;
}
