#include "../utilities/template.h"

#include "../../content/number-theory/phiFunction.h"

int main() {
	calculatePhi();
	rep(n,1,1500) {
		int c = 0;
		rep(k,1,n+1) c += __gcd(k, n) == 1;
		assert(phi[n] == c);
	}
	// sum of phi(d) over d | n is n, which determines phi completely
	const int lim = 1000000;
	vi sum(lim);
	rep(d,1,lim) for (int j = d; j < lim; j += d) sum[j] += phi[d];
	rep(n,1,lim) assert(sum[n] == n);
	rep(n,LIM-100,LIM) { // up to the end of the array
		int m = n, r = n;
		for (int p = 2; p * p <= m; p++) if (m % p == 0) {
			r = r / p * (p - 1);
			while (m % p == 0) m /= p;
		}
		if (m > 1) r = r / m * (m - 1);
		assert(phi[n] == r);
	}
	cout<<"Tests passed!"<<endl;
}
