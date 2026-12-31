#include "../utilities/template.h"

#include "../../content/combinatorial/multinomial.h"

int main() {
	vector<ll> fac(21, 1);
	rep(i,1,21) fac[i] = i * fac[i-1];
	rep(it,0,100000) {
		vi v(rand() % 6);
		int sum = 0;
		for (int& x : v) x = rand() % min(8, 19 - sum), sum += x;
		ll ans = fac[sum];
		for (int x : v) ans /= fac[x];
		assert(multinomial(v) == ans);
	}
	vi big{30, 30}; // 60! itself does not fit
	assert(multinomial(big) == 118264581564861424LL);
	cout<<"Tests passed!"<<endl;
}
