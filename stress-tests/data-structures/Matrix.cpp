#include "../utilities/template.h"

#include "../../content/data-structures/Matrix.h"
#include "../../content/data-structures/SubMatrix.h"

template<int N> void testMatrix() {
	rep(it,0,300) {
		Matrix<ll, N> A, P;
		array<ll, N> vec, cur;
		rep(i,0,N) {
			rep(j,0,N) A.d[i][j] = rand() % 7 - 3;
			P.d[i][i] = 1;
			cur[i] = vec[i] = rand() % 7 - 3;
		}
		rep(p,0,12) { // A^p, by repeated multiplication
			assert((A^p).d == P.d);
			assert((A^p) * vec == cur);
			Matrix<ll, N> Q;
			array<ll, N> nx{};
			rep(i,0,N) rep(j,0,N) {
				nx[i] += A.d[i][j] * cur[j];
				rep(k,0,N) Q.d[i][k] += P.d[i][j] * A.d[j][k];
			}
			P = Q, cur = nx;
		}
	}
}

int main() {
	Matrix<int, 3> A;
	A.d = {{{{1,2,3}}, {{4,5,6}}, {{7,8,9}}}}; // the example from the header
	array<int, 3> vec = {1,2,3};
	assert(((A^2) * vec == array<int, 3>{228, 516, 804}));
	testMatrix<1>(), testMatrix<2>(), testMatrix<4>();

	rep(it,0,300) {
		int R = rand() % 6 + 1, C = rand() % 6 + 1;
		vector<vi> m(R, vi(C));
		for (vi& r : m) for (int& x : r) x = rand() % 21 - 10;
		SubMatrix<int> s(m);
		rep(u,0,R+1) rep(l,0,C+1) rep(d,u,R+1) rep(r,l,C+1) {
			int sum = 0;
			rep(i,u,d) rep(j,l,r) sum += m[i][j];
			assert(s.sum(u, l, d, r) == sum);
		}
	}
	cout<<"Tests passed!"<<endl;
}
