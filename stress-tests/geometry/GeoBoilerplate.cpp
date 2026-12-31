#include "../utilities/template.h"

#include "../../content/geometry/GeoBoilerplate.h"

int main() {
	srand(1);
	rep(it,0,10000) {
		int a = rand()%9-4, b = rand()%9-4, c = rand()%9-4, d = rand()%9-4, e = rand()%9-4, f = rand()%9-4;
		pt p{(PT)a,(PT)b}, q{(PT)c,(PT)d}, r{(PT)e,(PT)f};
		assert(p.X == a && p.Y == b);
		assert(cross(p, q) == a*d - b*c);
		assert(in(p, q) == a*c + b*d);
		assert(norm(p) == a*a + b*b);
		assert(ccw(p, q, r) == (c-a)*(f-b) - (d-b)*(e-a));
		assert(sgn(cross(p, q)) == (a*d > b*c ? 1 : a*d < b*c ? -1 : 0));
		assert(comp(p, q) == (pii(a, b) < pii(c, d)));
		assert(PtCmp()(p, q) == comp(p, q));
	}
	istringstream in("3 -4");
	auto old = cin.rdbuf(in.rdbuf());
	pt p; read(p);
	cin.rdbuf(old);
	assert(p == pt(3, -4));
	cout<<"Tests passed!"<<endl;
}
