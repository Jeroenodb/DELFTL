#include "../utilities/template.h"

#include "../../content/geometry/MinimumEnclosingCircle.h"
#include "../utilities/randGeo.h"

int main() {
	srand(2);
	rep(it,0,50000) {
		int n = rand() % 8 + 1;
		auto ps = randIntPts(n, rand() % 10 + 1);

		// The circle is determined by two or three of the points
		double best = 1e9;
		auto check = [&](pt o, double r) {
			for (pt p : ps) if (abs(p-o) > r + 1e-9) return;
			best = min(best, r);
		};
		rep(i,0,n) rep(j,0,i+1) {
			check((ps[i]+ps[j])/2.0, abs(ps[i]-ps[j])/2);
			rep(k,0,j) if (ccw(ps[i], ps[j], ps[k]) != 0)
				check(ccCenter(ps[i], ps[j], ps[k]), ccRadius(ps[i], ps[j], ps[k]));
		}

		auto [o, r] = mec(ps);
		assert(abs(r - best) < 1e-6);
		for (pt p : ps) assert(abs(p-o) < r + 1e-6);
	}
	cout<<"Tests passed!"<<endl;
}
