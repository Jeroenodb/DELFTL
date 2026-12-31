#include "../utilities/template.h"

static unsigned RA = 1231231;
int ra() {
	RA *= 574841;
	RA += 14;
	return RA >> 8;
}

// https://en.wikipedia.org/wiki/Dihedral_group_of_order_6
const int lut[6][6] = {
	{0, 1, 2, 3, 4, 5},
	{1, 0, 4, 5, 2, 3},
	{2, 5, 0, 4, 3, 1},
	{3, 4, 5, 0, 1, 2},
	{4, 3, 1, 2, 5, 0},
	{5, 2, 3, 1, 0, 4}
};

// Test the actual header with both max and a non-commutative operation, for
// which INT_MIN (the header's default) acts as the identity.
bool nonabelian;
int op(int a, int b) {
	if (!nonabelian) return a > b ? a : b;
	return a == INT_MIN ? b : b == INT_MIN ? a : lut[a][b];
}
#define max op
#include "../../content/data-structures/SegmentTree.h"
#undef max

int main() {
	{
		Tree t(0);
		assert(t.query(0, 0).mx == INT_MIN);
	}

	rep(mode,0,2) rep(n,1,10) {
		nonabelian = mode;
		Tree tr(n);
		vi v(n, INT_MIN);
		rep(it,0,100000) {
			int i = ra() % (n+1), j = ra() % (n+1);
			if (ra() % 100 < 30) {
				int res = INT_MIN;
				rep(k,i,j) res = op(res, v[k]);
				assert(res == tr.query(i,j).mx);
			}
			else {
				i = min(i, n-1);
				v[i] = ra() / 4 % 6;
				tr.update(i, {v[i]});
			}
		}
	}
	cout<<"Tests passed!"<<endl;
}
