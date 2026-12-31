#include "../utilities/template.h"

#include "../../content/geometry/ConvexHull.h"
#include "../../content/geometry/HullDiameter.h"
#include "../utilities/randGeo.h"

int main() {
	srand(2);
	rep(it,0,200000) {
		auto ps = randIntPts(rand()%10 + 1, rand()%6 + 1);
		// Also non-integer coordinates, when PT is a floating point type
		if (is_floating_point_v<PT> && it % 2) for (pt& p : ps) p /= 8;
		G best = 0;
		for (pt p : ps) for (pt q : ps) best = max(best, norm(p-q));
		auto [a, b] = hullDiameter(convexHull(ps));
		assert(norm(a-b) == best);
		assert(count(all(ps), a) && count(all(ps), b));
	}
	cout<<"Tests passed!"<<endl;
}
