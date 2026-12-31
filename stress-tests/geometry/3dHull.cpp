#include "../utilities/template.h"

#include "../../content/geometry/3dHull.h"
#include "../../content/geometry/PolyhedronVolume.h"

int main() {
	srand(1);
	int tested = 0;
	rep(it,0,20000) {
		int n = rand()%8 + 4, lim = rand()%30 + 3;
		vector<P3> ps;
		rep(i,0,n) {
			double x = rand()%lim, y = rand()%lim, z = rand()%lim;
			ps.emplace_back(x, y, z);
		}
		// Exact, since the coordinates are small integers
		auto vol = [&](int i, int j, int k, int l) {
			return (ps[j]-ps[i]).cross(ps[k]-ps[i]).dot(ps[l]-ps[i]);
		};
		bool coplanar = false; // not supported
		rep(i,0,n) rep(j,0,i) rep(k,0,j) rep(l,0,k) coplanar |= vol(i, j, k, l) == 0;
		if (coplanar) continue;
		tested++;

		P3 mid;
		for (P3 p : ps) mid = mid + p/n;
		set<vi> faces, found; // outward facing, rotated such that the smallest is first
		double expected = 0;
		rep(i,0,n) rep(j,i+1,n) rep(k,i+1,n) if (j != k) {
			bool ok = true;
			rep(l,0,n) if (l != i && l != j && l != k) ok &= vol(i, j, k, l) < 0;
			if (!ok) continue;
			faces.insert({i, j, k});
			expected += abs((ps[i]-mid).cross(ps[j]-mid).dot(ps[k]-mid))/6;
		}
		auto res = hull3d(ps);
		for (F f : res) {
			vi v = {f.a, f.b, f.c};
			rotate(v.begin(), min_element(all(v)), v.end());
			found.insert(v);
			// q is an outward normal
			P3 nrm = (ps[f.b]-ps[f.a]).cross(ps[f.c]-ps[f.a]);
			assert(f.q.cross(nrm).dist2() == 0 && f.q.dot(nrm) > 0);
		}
		assert(sz(found) == sz(res) && found == faces);
		assert(abs(signedPolyVolume(ps, res) - expected) < 1e-6);
	}
	assert(tested > 1000);
	cout<<"Tests passed!"<<endl;
}
