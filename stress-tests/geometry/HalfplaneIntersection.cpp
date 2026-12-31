#include "../utilities/template.h"

#include "geoLL.h" // the header uses gcd and exact arithmetic
#include "../../content/geometry/HalfplaneIntersection.h"
#include "../utilities/randGeo.h"

typedef array<bi, 3> H; // homogeneous point (x/w, y/w), w > 0
H inter(const line& a, const line& b) { // Cramer, assumes they are not parallel
	H r = {(bi)a.c*b.p.Y - (bi)b.c*a.p.Y, (bi)a.p.X*b.c - (bi)b.p.X*a.c, cross(a.p, b.p)};
	if (r[2] < 0) for (bi& x : r) x = -x;
	return r;
}
bool eq(H a, H b) { return a[0]*b[2] == b[0]*a[2] && a[1]*b[2] == b[1]*a[2]; }

int main() {
	srand(1);
	int empty = 0, full = 0;
	rep(it,0,100000) {
		int lim = rand()%5 + 1;
		vector<line> hp;
		rep(i,0,rand()%8) {
			pt a = randIntPt(lim), b = randIntPt(lim);
			if (a != b) hp.emplace_back(a, b);
		}
		auto res = halfplaneintersection(hp);

		// Brute force: vertices are the intersections of two of the lines which lie
		// in all the halfplanes.
		const ll oo = 1e9;
		vector<pt> box = {{oo,oo}, {-oo,oo}, {-oo,-oo}, {oo,-oo}};
		rep(i,0,4) hp.emplace_back(box[i], box[(i+1)%4]);
		vector<H> vs;
		vector<int> cnt; // number of vertices per line
		rep(i,0,sz(hp)) {
			vector<H> on;
			rep(j,0,sz(hp)) if (cross(hp[i].p, hp[j].p) != 0) {
				H v = inter(hp[i], hp[j]);
				bool ok = true;
				for (auto& l : hp) ok &= l.p.X*v[0] + l.p.Y*v[1] <= l.c*v[2];
				auto same = [&](H o) { return eq(v, o); };
				if (ok && none_of(all(on), same)) on.push_back(v);
				if (ok && none_of(all(vs), same)) vs.push_back(v);
			}
			cnt.push_back(sz(on));
		}
		// Positive area iff there are >= 3 vertices, since a segment or a point
		// has at most two.
		if (sz(vs) < 3) {
			assert(res.empty());
			empty++;
			continue;
		}
		full++;
		// One line for each side, in ccw order
		int n = sz(res);
		assert(n == sz(vs));
		rep(i,0,n) {
			H v = inter(res[i], res[(i+1)%n]);
			assert(cross(res[i].p, res[(i+1)%n].p) > 0);
			assert(any_of(all(vs), [&](H o) { return eq(v, o); }));
			rep(j,0,i) assert(!eq(v, inter(res[j], res[(j+1)%n])));
			bool found = false;
			rep(j,0,sz(hp)) found |= cnt[j] == 2 && hp[j].p == res[i].p && hp[j].c == res[i].c;
			assert(found);
		}
	}
	assert(empty > 1000 && full > 1000);
	cout<<"Tests passed!"<<endl;
}
