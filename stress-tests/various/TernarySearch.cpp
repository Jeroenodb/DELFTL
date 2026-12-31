#include "../utilities/template.h"

#include "../../content/various/TernarySearch.h"

int main() {
	rep(it,0,200000) {
		int n = rand() % 25 + 1, top = rand() % n, a = rand() % 10 - 5;
		vi v(n);
		rep(i,1,top+1) v[i] = v[i-1] + rand() % 3 + 1; // strictly increasing
		rep(i,top+1,n) v[i] = v[i-1] - rand() % 3; // non-increasing
		assert(ternSearch(a, a+n-1, [&](int i) { return v.at(i-a); }) == a + top);
	}
	cout<<"Tests passed!"<<endl;
}
