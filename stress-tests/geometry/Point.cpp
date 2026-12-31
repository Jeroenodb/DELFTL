#include "../utilities/template.h"

#include "../../content/geometry/Point.h"

typedef Point<double> P;
typedef Point<ll> L;
bool eq(P a, P b) { return (a-b).dist() < 1e-9; }

int main() {
	srand(1);
	rep(it,0,10000) {
		int a = rand()%9-4, b = rand()%9-4, c = rand()%9-4, d = rand()%9-4, e = rand()%9-4, f = rand()%9-4;
		L l(a, b), m(c, d), n(e, f);
		assert(l + m == L(a+c, b+d) && l - m == L(a-c, b-d) && l*3 == L(3*a, 3*b) && (l*3)/3 == l);
		assert((l < m) == (pii(a, b) < pii(c, d)) && (l == m) == (pii(a, b) == pii(c, d)));
		assert(l.cross(m) == a*d - b*c && l.dot(m) == a*c + b*d && l.dist2() == a*a + b*b);
		assert(l.cross(m, n) == (c-a)*(f-b) - (d-b)*(e-a));
		assert(sgn(l.cross(m)) == (a*d > b*c ? 1 : a*d < b*c ? -1 : 0));
		assert(l.perp() == L(-b, a));
		P p(a, b);
		assert(abs(p.dist() - hypot(a, b)) < 1e-9);
		double ang = e + 0.1;
		complex<double> r = complex<double>(a, b) * polar(1.0, ang);
		assert(eq(p.rotate(ang), P(r.real(), r.imag())));
		if (!a && !b) continue;
		assert(eq(P(cos(p.angle()), sin(p.angle())), p.unit()) && eq(p.unit()*p.dist(), p));
		assert(eq(p.normal(), p.unit().rotate(acos(0))));
	}
	stringstream ss; ss << L(1, -2);
	assert(ss.str() == "(1,-2)");
	cout<<"Tests passed!"<<endl;
}
