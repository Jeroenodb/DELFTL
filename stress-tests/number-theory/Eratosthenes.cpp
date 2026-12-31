#include "../utilities/template.h"

#include "../../content/number-theory/FastEratosthenes.h"
#include "../../content/number-theory/Eratosthenes.h"

int main() {
	vi pr;
	rep(i,2,2000) {
		bool ok = true;
		for (int p : pr) ok &= i % p != 0;
		if (ok) pr.push_back(i);
	}
	rep(lim,0,400) {
		assert(eratosthenesSieve(lim) == vi(pr.begin(), lower_bound(all(pr), lim)));
		rep(i,0,lim) assert(isprime[i] == binary_search(all(pr), i));
	}

	vi pr1 = eratosthenesSieve(LIM), pr2 = eratosthenes();
	assert(sz(pr1) == 78498 && pr1 == pr2);
	rep(i,0,LIM) assert(isprime[i] == isPrime[i]);
	assert(sz(eratosthenesSieve(MAX_PR)) == 348513);
	cout<<"Tests passed!"<<endl;
}
