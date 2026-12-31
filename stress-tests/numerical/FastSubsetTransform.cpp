#include "../utilities/template.h"

#include "../../content/numerical/FastSubsetTransform.h"

// Only the AND version can be tested, OR and XOR are commented out in the header.
int main() {
	rep(it,0,10) rep(k,0,10) {
		vi a(1 << k), b = a, target = a;
		for(auto &x: a) x = rand() % 6 - 2;
		for(auto &x: b) x = rand() % 6 - 2;
		rep(i,0,1 << k) rep(j,0,1 << k) target[i & j] += a[i] * b[j];
		assert(conv(a, b) == target);
		vi c = a;
		FST(c, false);
		FST(c, true);
		assert(c == a);
	}
	cout<<"Tests passed!"<<endl;
}
