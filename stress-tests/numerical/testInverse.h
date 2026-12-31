// Shared by PowerseriesInverse.cpp and PowerseriesInverseFast.cpp

void test(const vl& a, int n) {
	vl b = inverse(a, n);
	assert(sz(b) == n);
	for (ll x : b) assert(0 <= x && x < mod);
	vl c = simpleConv(a, b);
	rep(i,0,min(n, sz(c))) assert(c[i] == (i == 0));
}

int main() {
	rep(n,0,40) rep(len,1,40) for (ll hi : {1LL, 2LL, mod - 1}) {
		vl a = randPoly(len, hi);
		a[0] = ra(1, hi);
		test(a, n);
	}
	for (int n : {1000, 1024, 1025}) for (int len : {n, 3, 2 * n}) {
		vl a = randPoly(len);
		a[0] = mod - 1;
		test(a, n);
	}
	cout<<"Tests passed!"<<endl;
}
