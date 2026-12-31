#include "../utilities/template.h"

// ModSqrt needs the modpow with three arguments
#include "../../content/number-theory/ModSqrt.h"

int main() {
	rep(p,2,4000) {
		rep(i,2,p) if (p % i == 0) goto next;
		rep(a,0,p) {
			if (p != 2 && modpow(a, (p-1)/2, p) == ull(p-1)) continue;
			ll x = sqrt(a, p);
			assert(0 <= x && x < p);
			assert(x * x % p == a);
		}
next:;
	}
	for (ll p : {998244353LL, 1000000007LL, 15LL << 27 | 1}) rep(i,0,1000) {
		ll y = rand() % p, x = sqrt(y * y % p, p);
		assert(x == y || x == p - y);
	}
	mt19937_64 rng(1); // products of these do not fit in a ll
	for (ll p : {8589934609LL, 2305843009213694009LL, 7000000000000000361LL}) rep(i,0,1000) {
		ll y = rng() % p, x = sqrt(modmul(y, y, p), p);
		assert(x == y || x == p - y);
	}
	cout<<"Tests passed!"<<endl;
}
