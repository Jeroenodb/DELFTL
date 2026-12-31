#include "../utilities/template.h"

#include "../../content/geometry/ConvexHull.h"
#include "../../content/geometry/LineHullIntersection.h"
#include "../utilities/randGeo.h"

typedef array<int, 2> A;
int main() {
	srand(2);
	rep(it,0,500000) {
		int lim = rand()%10 + 1;
		auto h = convexHull(randIntPts(rand()%15 + 1, lim));
		pt a = randIntPt(lim), b = randIntPt(lim);
		int n = sz(h);
		if (a == b || n < 3) continue; // no line, or no polygon

		// Sides which are hit (in the inside or at their first corner), sorted by
		// their position on the line
		vi zero, side(n);
		vector<pair<double, int>> hits;
		rep(i,0,n) {
			side[i] = sgn(ccw(a, b, h[i]));
			if (!side[i]) zero.push_back(i);
		}
		rep(i,0,n) {
			int j = (i+1)%n;
			double s = abs((double)ccw(a, b, h[i])), t = abs((double)ccw(a, b, h[j]));
			double pi = (double)in(h[i], b-a), pj = (double)in(h[j], b-a);
			if (!side[i]) hits.emplace_back(pi, i);
			else if (side[i]*side[j] < 0) hits.emplace_back((pi*t + pj*s)/(s+t), i);
		}
		sort(all(hits));
		assert(sz(hits) <= 2);

		A exp = {-1, -1};
		if (sz(hits) == 1) exp = {hits[0].second, -1};
		if (sz(hits) == 2) exp = {hits[0].second, hits[1].second};
		if (sz(zero) == 2) { // possibly along a side
			if (zero[1] == zero[0] + 1) exp = {zero[0], zero[0]};
			else if (zero[0] == 0 && zero[1] == n-1) exp = {n-1, n-1};
		}
		assert(lineHull(a, b, h) == exp);
	}
	cout<<"Tests passed!"<<endl;
}
