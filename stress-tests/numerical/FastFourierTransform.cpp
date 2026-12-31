#include "../utilities/template.h"

#include "../../content/numerical/FastFourierTransform.h"

int main() {
	for (int n : {8, 1, 2, 64, 4, 128, 32}) {
		vector<C> a(n), b;
		rep(i,0,n) a[i] = C(rand() % 10 - 5, rand() % 10 - 5);
		b = a;
		fft(b);
		rep(k,0,n) {
			C sum{};
			rep(x,0,n) sum += a[x] * polar(1.0, 2 * M_PI * k * x / n);
			assert(abs(sum - b[k]) < 1e-9);
		}
		// inverse, as in the description
		reverse(1 + all(b));
		fft(b);
		rep(i,0,n) assert(abs(b[i] / (double)n - a[i]) < 1e-9);
	}
	cout<<"Tests passed!"<<endl;
}
