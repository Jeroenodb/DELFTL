#pragma once

#include "../../content/geometry/GeoBoilerplate.h"

// Random integer point in [-lim, lim)^2
pt randIntPt(int lim) {
	PT x = rand() % (lim * 2) - lim, y = rand() % (lim * 2) - lim;
	return {x, y};
}
vector<pt> randIntPts(int n, int lim) {
	vector<pt> r(n);
	for (pt& p : r) p = randIntPt(lim);
	return r;
}
