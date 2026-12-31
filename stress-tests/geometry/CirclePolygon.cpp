#include "../utilities/template.h"

#include "../../content/geometry/CirclePolygonIntersection.h"
#include "../../content/geometry/Point.h"
#include "../utilities/randGeo.h"
#include "../utilities/genPolygon.h"

namespace orig{
typedef Point<long double> P;
long double areaCT(P pa, P pb, long double r) {
    if (pa.dist() < pb.dist()) swap(pa, pb);
    if (sgn(pb.dist()) == 0) return 0;
    long double a = pb.dist(), b = pa.dist(), c = (pb - pa).dist();
    long double sinB = fabs(pb.cross(pb - pa) / a / c), cosB = pb.dot(pb - pa) / a / c,
           sinC = fabs(pa.cross(pb) / a / b), cosC = pa.dot(pb) / a / b;
    long double B = atan2(sinB, cosB), C = atan2(sinC, cosC);
    if (a > r) {
        long double S = C / 2 * r * r, h = a * b * sinC / c;
        if (h < r && B < M_PI / 2)
            S -= (acos(h / r) * r * r - h * sqrt(r * r - h * h));
        return S;
    } else if (b > r) {
        long double theta = M_PI - B - asin(sinB / r * a);
        return a * r * sin(theta) / 2 + (C - theta) / 2 * r * r;
    } else return sinC * a * b / 2;
}
long double circlePoly(P c, long double r, vector<P> poly) {
    long double area = 0;
    rep(i,0,sz(poly)){
        auto a = poly[i] - c, b = poly[(i+1)%sz(poly)] - c;
        area += areaCT(a, b, r) * sgn(a.cross(b));
    }
    return area;
}
}

int main() {
	srand(1);
	rep(it,0,30000) {
		int lim = rand()%4 + 1;
		auto poly = genPolygon(randIntPts(10, lim));
		pt c = randIntPt(lim);
		double r = rand()%(4*lim) + rand()%2*0.3;

		vector<orig::P> poly2;
		for (pt p : poly) poly2.emplace_back(p.X, p.Y);
		auto res1 = circlePoly(c, r, poly);
		auto res2 = orig::circlePoly(orig::P(c.X, c.Y), r, poly2);
		assert(abs(res1 - res2) < 1e-8);
	}
	cout<<"Tests passed!"<<endl;
}
