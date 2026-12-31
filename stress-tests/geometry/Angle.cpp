#include "../utilities/template.h"

#include "../../content/geometry/Angle.h"

const double PI = acos(-1);
double val(Angle a) { // total angle in radians
	double r = atan2(a.y, a.x);
	return (r < 0 ? r + 2*PI : r) + 2*PI*a.t;
}
bool eq(double a, double b) { return abs(a-b) < 1e-9; }
Angle rnd(int t) {
	int x = 0, y = 0;
	while (!x && !y) x = rand()%7-3, y = rand()%7-3;
	return {x, y, rand()%(2*t+1)-t};
}
bool sameVec(Angle a, Angle b) { return a.x == b.x && a.y == b.y; }

int main() {
	srand(1);
	rep(it,0,300000) {
		Angle a = rnd(2), b = rnd(2);
		assert((a < b) == (val(a) < val(b) - 1e-9));
		assert(eq(val(a.t90()), val(a) + PI/2));
		assert(eq(val(a.t180()), val(a) + PI));
		assert(eq(val(a.t360()), val(a) + 2*PI));

		Angle d = angleDiff(a, b);
		assert(eq(val(d), val(b) - val(a)));

		// a + vector b: turns by less than 180 degrees
		if (a.x + b.x || a.y + b.y) {
			Angle s = a + b;
			assert(s.x == a.x + b.x && s.y == a.y + b.y);
			assert(abs(val(s) - val(a)) < PI + 1e-9);
		}
		// two points in the same rotation
		b.t = a.t;
		auto [l, r] = segmentAngles(a, b);
		assert(val(r) - val(l) > -1e-9 && val(r) - val(l) < PI + 1e-9);
		assert((sameVec(l, a) && sameVec(r, b)) || (sameVec(l, b) && sameVec(r, a)));
	}

	// The sweep from the usage comment
	rep(it,0,2000) {
		int n = rand()%8 + 1;
		vector<Angle> v;
		rep(i,0,n) v.push_back(rnd(0));
		sort(all(v));
		rep(i,0,n) v.push_back(v[i].t360());
		int j = 0;
		rep(i,0,n) {
			while (v[j] < v[i].t180()) ++j;
			int cnt = 0;
			rep(k,i+1,i+n) cnt += val(v[k]) < val(v[i]) + PI - 1e-9;
			assert(j - i - 1 == cnt);
		}
	}
	cout<<"Tests passed!"<<endl;
}
