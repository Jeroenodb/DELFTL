#include "../utilities/template.h"

#include "../../content/geometry/Point3D.h"
#include "../../content/geometry/PolyhedronVolume.h"

typedef Point3D<double> P3;
struct F { int a, b, c; };

int main() {
	srand(1);
	auto rnd = [] { double x = rand()%9-4, y = rand()%9-4, z = rand()%9-4; return P3(x, y, z); };
	rep(it,0,10000) {
		// Prism over a (non-convex) L-shape with area 3, under an affine map
		vector<pii> base = {{0,0}, {2,0}, {2,1}, {1,1}, {1,2}, {0,2}};
		P3 o = rnd(), x = rnd(), y = rnd(), z = rnd();
		vector<P3> p;
		rep(h,0,2) for (auto [i, j] : base) p.push_back(o + x*i + y*j + z*h);
		vector<F> f;
		rep(i,0,6) {
			int j = (i+1)%6;
			f.push_back({i, j, j+6});
			f.push_back({i, j+6, i+6});
		}
		// The corner (1,1) sees the whole base
		rep(k,1,5) {
			int i = (3+k)%6, j = (3+k+1)%6;
			f.push_back({3, j, i});
			f.push_back({9, i+6, j+6});
		}
		double det = x.cross(y).dot(z);
		assert(abs(signedPolyVolume(p, f) - 3*det) < 1e-8);
	}
	cout<<"Tests passed!"<<endl;
}
