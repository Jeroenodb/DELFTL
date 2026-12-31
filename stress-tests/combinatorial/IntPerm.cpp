#include "../utilities/template.h"

#include "../../content/combinatorial/IntPerm.h"

int main() {
	int fac = 1;
	rep(n,0,9) { // bijection from permutations of 0..n-1 to [0, n!)
		if (n) fac *= n;
		vi v(n), seen(fac);
		iota(all(v), 0);
		do {
			vi w = v;
			int x = permToInt(w);
			assert(0 <= x && x < fac && !seen[x]++);
		} while (next_permutation(all(v)));
	}
	cout<<"Tests passed!"<<endl;
}
