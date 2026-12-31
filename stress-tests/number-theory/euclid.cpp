#include "../utilities/template.h"

#include "../../content/number-theory/euclid.h"

void test(ll a, ll b) {
	ll x, y, g = euclid(a, b, x, y);
	assert(g == __gcd(a, b));
	assert((__int128)a * x + (__int128)b * y == g);
	if (g == 1 && b > 1) assert(((__int128)x + b) * a % b == 1);
	if (a && b) assert(abs(x) <= b && abs(y) <= a);
}

int main() {
	rep(a,0,300) rep(b,0,300) test(a, b);
	mt19937_64 rng(1);
	rep(it,0,200000) test(rng() >> (1 + rng() % 63), rng() >> (1 + rng() % 63));
	cout<<"Tests passed!"<<endl;
}
