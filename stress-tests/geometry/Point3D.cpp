#include "../utilities/template.h"

#include "../../content/geometry/Point3D.h"

typedef Point3D<ll> L;
typedef Point3D<double> P;
bool eq(P a, P b) { return (a-b).dist() < 1e-9; }
L rnd() { ll x = rand()%7-3, y = rand()%7-3, z = rand()%7-3; return L(x, y, z); }
P conv(L a) { return P(a.x, a.y, a.z); }

int main() {
	srand(1);
	const L zero, ex(1,0,0), ey(0,1,0), ez(0,0,1);
	assert(ex.cross(ey) == ez && ey.cross(ez) == ex && ez.cross(ex) == ey);
	assert(eq(P(1,0,0).rotate(acos(0), P(0,0,5)), P(0,1,0))); // ccw
	rep(it,0,100000) {
		L a = rnd(), b = rnd(), c = rnd();
		assert(a+b-b == a && a*3 == a+a+a && a*3/3 == a);
		assert((a < b) == (make_tuple(a.x, a.y, a.z) < make_tuple(b.x, b.y, b.z)));
		assert(a.dot(b) == a.x*b.x + a.y*b.y + a.z*b.z && a.dist2() == a.dot(a));
		// a x (b x c) = b(a.c) - c(a.b), a x a = 0
		assert(a.cross(b.cross(c)) == b*a.dot(c) - c*a.dot(b) && a.cross(a) == zero);
		if (a == zero) continue;

		P p = conv(a), q = conv(b), u = p.unit();
		assert(abs(u.dist() - 1) < 1e-9 && eq(u*p.dist(), p));
		double th = p.theta(), ph = p.phi();
		assert(eq(P(sin(th)*cos(ph), sin(th)*sin(ph), cos(th)), u));
		if (!(a.cross(b) == zero)) {
			P n = p.normal(q);
			assert(abs(n.dist() - 1) < 1e-9 && abs(n.dot(p)) < 1e-9 && abs(n.dot(q)) < 1e-9);
			assert(n.dot(p.cross(q)) > 0);
		}
		// Rotate q around p: keeps the component along p and the length, and turns
		// the perpendicular part by the angle
		double ang = rand()%100/10.0 - 5;
		P r = q.rotate(ang, p), f = q - u*u.dot(q), g = r - u*u.dot(r);
		assert(abs(r.dot(u) - q.dot(u)) < 1e-9 && abs(r.dist() - q.dist()) < 1e-9);
		assert(abs(f.dot(g) - f.dist2()*cos(ang)) < 1e-8);
		assert(abs(f.cross(g).dot(u) - f.dist2()*sin(ang)) < 1e-8);
	}
	cout<<"Tests passed!"<<endl;
}
