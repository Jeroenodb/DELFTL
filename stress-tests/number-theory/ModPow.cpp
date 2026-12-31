#include "../utilities/template.h"

#include "../../content/number-theory/ModPow.h"

int main() {
	rep(b,0,50) {
		ll cur = 1;
		rep(e,0,100) assert(modpow(b, e) == cur), cur = cur * b % mod;
	}
	mt19937_64 rng(1);
	rep(it,0,100000) {
		ll b = rng() % (mod - 1) + 1, e = rng() >> 2, f = rng() >> 2;
		assert(modpow(b, mod - 1) == 1); // Fermat
		assert(modpow(b, e + f) == modpow(b, e) * modpow(b, f) % mod);
	}
	cout<<"Tests passed!"<<endl;
}
