#include "../utilities/template.h"

#include "../../content/geometry/ClosestPair.h"
#include "../utilities/randGeo.h"

void test(int its, int n, int lim) {
	rep(it,0,its) {
		auto ps = randIntPts(rand()%n + 2, rand()%lim + 1);
		// Also non-integer coordinates, when PT is a floating point type
		if (is_floating_point_v<PT> && it % 2) for (pt& p : ps) p /= 8;
		G best = norm(ps[0] - ps[1]);
		rep(i,0,sz(ps)) rep(j,0,i) best = min(best, norm(ps[i] - ps[j]));
		auto [a, b] = closest(ps);
		assert(norm(a-b) == best);
		assert(a == b ? count(all(ps), a) > 1 : count(all(ps), a) && count(all(ps), b));
	}
}
int main() {
	srand(1);
	test(200000, 15, 10);
	test(30, 2000, 100000);
	cout<<"Tests passed!"<<endl;
}
