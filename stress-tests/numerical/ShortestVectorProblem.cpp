#include "../utilities/template.h"

#include "../../content/numerical/ShortestVectorProblem.h"

int main() {
	rng.seed(1);
	vvl ex = Gauss({{1,1,1}, {2,1,2}, {3,5,6}}, 10);
	assert(!ex.empty());

	mt19937 gen(1);
	rep(it,0,300) {
		// adj(M) * v is divisible by det(M) iff v is in the lattice of the rows of M
		vvl M(3, vl(3)), adj = M;
		ll det = 0;
		while (!det) {
			for (auto& r : M) for (ll& x : r) x = (int)(gen() % 11) - 5;
			rep(i,0,3) rep(j,0,3) {
				int a = (j+1)%3, b = (j+2)%3, c = (i+1)%3, d = (i+2)%3;
				adj[i][j] = M[a][c] * M[b][d] - M[a][d] * M[b][c];
			}
			det = M[0][0]*adj[0][0] + M[0][1]*adj[1][0] + M[0][2]*adj[2][0];
		}
		auto inLattice = [&](vl v) { // v * M^-1 is integer
			rep(j,0,3) if ((v[0]*adj[0][j] + v[1]*adj[1][j] + v[2]*adj[2][j]) % det) return false;
			return true;
		};
		ll best = 100; // norms are at most 75
		rep(x,-9,10) rep(y,-9,10) rep(z,-9,10) {
			ll d = x*x + y*y + z*z;
			if (d && d < best && inLattice({x, y, z})) best = d;
		}
		ll res = 1e18;
		for (vl& v : Gauss(M, 1000)) {
			assert(inLattice(v));
			ll d = (ll)inp(v, v);
			assert(d > 0);
			res = min(res, d);
		}
		assert(res == best);
	}
	cout<<"Tests passed!"<<endl;
}
