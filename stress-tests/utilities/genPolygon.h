#pragma once

// Translated from Python code posted here: https://codeforces.com/blog/entry/63058?#comment-472788
// May generate polygons with colinear points (up to 180 degree angles). Won't generate polygons with duplicate points. The polygon is counter-clockwise.
#include "../../content/geometry/GeoBoilerplate.h"
#include "random.h"

pair<bool, vector<pt>> conquer(vector<pt> pts, int depth) {
    if (depth>100) {
        return {false, {}};
    }
    if (sz(pts) <= 2) return {true,pts};
    if (sz(pts) == 3) {
        swap(pts[1], pts[2]);
        return {true,pts};
    }

    int divideId = randRange(2, sz(pts));
    pt p1 = pts[divideId];
    double divideK = randDouble(0.01, 0.99);
    complex<double> p2(divideK*(pts[1].X-pts[0].X) + pts[0].X, divideK*(pts[1].Y - pts[0].Y) + pts[0].Y);
    vector<double> line = {p2.Y - p1.Y, p1.X - p2.X, -p1.X*p2.Y + p1.Y*p2.X};
    int idx0 = ((line[0]*pts[0].X + line[1]*pts[0].Y + line[2]) >=0);
    int idx1 = ((line[0]*pts[1].X + line[1]*pts[1].Y + line[2]) >=0);
    if (idx0==idx1)
        return conquer(pts, depth+1);
    array<vector<pt>, 2> S;
    S[idx0].push_back(pts[0]);
    S[idx0].push_back(p1);
    S[!idx0].push_back(p1);
    S[!idx0].push_back(pts[1]);
    rep(i,2,sz(pts)) {
        if (i == divideId) continue;
        int idx = ((line[0]*pts[i].X + line[1]*pts[i].Y + line[2]) >=0);
        S[idx].push_back(pts[i]);
    }
    auto pa = conquer(S[idx0], depth+1);
    auto pb = conquer(S[!idx0], depth+1);
    if (!pa.first || !pb.first) return {false, {}};
    pb.second.erase(pb.second.begin());
    pa.second.insert(pa.second.end(), all(pb.second));
    return pa;
}
// The construction above goes wrong for some collinear points. Remove vertices until
// no edges touch, except neighbours in their common endpoint.
void makeSimple(vector<pt>& p) {
    auto on = [](pt a, pt b, pt c) { return ccw(a, b, c) == 0 && in(a-c, b-c) <= 0; };
    auto bad = [&](int i, int j) {
        int n = sz(p);
        pt a = p[i], b = p[(i+1)%n], c = p[j], d = p[(j+1)%n];
        if ((i+1)%n == j) return on(a, b, d) || on(c, d, a);
        if ((j+1)%n == i) return on(c, d, b) || on(a, b, c);
        return on(a, b, c) || on(a, b, d) || on(c, d, a) || on(c, d, b) ||
            (sgn(ccw(a, b, c)) * sgn(ccw(a, b, d)) < 0 && sgn(ccw(c, d, a)) * sgn(ccw(c, d, b)) < 0);
    };
    rep(i,0,sz(p)) rep(j,0,i) if (sz(p) > 3 && bad(j, i)) {
        p.erase(p.begin() + i);
        i = -1; // restart
        break;
    }
}
vector<pt> genPolygon(vector<pt> pts, int depth=0) {
    if (depth>100) return {pt{0,0}, pt{1,0}, pt{0,1}};
    sort(all(pts), comp);
    pts.resize(unique(all(pts)) - pts.begin());
    shuffle_vec(pts);
    if (sz(pts) <=3) {
        if (sz(pts) == 3 && ccw(pts[0], pts[1], pts[2]) < 0) reverse(all(pts));
        return pts;
    }
    vector<double> line ={(double)(pts[1].Y-pts[0].Y), (double)(pts[0].X - pts[1].X), (double)(-pts[0].X*pts[1].Y + pts[0].Y*pts[1].X)};
    array<vector<pt>, 2> S;
    S[0].push_back(pts[0]);
    S[0].push_back(pts[1]);
    S[1].push_back(pts[1]);
    S[1].push_back(pts[0]);
    rep(i,2,sz(pts)) {
        int idx = (line[0]*pts[i].X + line[1]*pts[i].Y + line[2]) >=0;
        S[idx].push_back(pts[i]);
    }
    auto ta = conquer(S[0],0);
    auto tb = conquer(S[1],0);
    auto pa=ta.second, pb=tb.second;
    if (!ta.first || !tb.first) {
        return genPolygon(pts, depth+1);
    }
    pa.erase(pa.begin());
    pb.erase(pb.begin());
    pa.insert(pa.end(), all(pb));
    makeSimple(pa);
    G area = 0;
    rep(i,0,sz(pa)) area += cross(pa[i], pa[(i+1)%sz(pa)]);
    if (area < 0) reverse(all(pa));
    return pa;
}

// Brute force: {area, integral of x, integral of y} of the union of simple
// polygons. Between two consecutive x-coordinates of vertices or crossings, each
// vertical cross-section consists of intervals with linearly moving endpoints, so
// two point Gauss quadrature is exact.
array<double, 3> bruteUnion(const vector<vector<pt>>& polys) {
    vector<pair<pt, pt>> es;
    vector<double> xs;
    for (auto& p : polys) rep(i,0,sz(p)) {
        es.emplace_back(p[i], p[(i+1)%sz(p)]);
        xs.push_back(p[i].X);
    }
    auto at = [](pair<pt, pt> e, double x) { // y-coordinate at x
        return e.first.Y + (x - e.first.X) * (e.second.Y - e.first.Y) / (e.second.X - e.first.X);
    };
    rep(i,0,sz(es)) rep(j,0,i) {
        auto [a, b] = es[i]; auto [c, d] = es[j];
        if (a.X == b.X || c.X == d.X) continue;
        double s = (double)(b.Y-a.Y)/(b.X-a.X) - (double)(d.Y-c.Y)/(d.X-c.X);
        if (abs(s) > 1e-9) xs.push_back((at(es[j], 0) - at(es[i], 0)) / s);
    }
    sort(all(xs));
    array<double, 3> res{};
    rep(i,1,sz(xs)) for (int side : {-1, 1}) {
        double w = xs[i] - xs[i-1], x = (xs[i] + xs[i-1])/2 + side*w/sqrt(12);
        if (w < 1e-10) continue;
        vector<pair<double, double>> iv;
        for (auto& p : polys) {
            vector<double> ys;
            rep(k,0,sz(p)) {
                pt a = p[k], b = p[(k+1)%sz(p)];
                if ((a.X < x) != (b.X < x)) ys.push_back(at({a, b}, x));
            }
            sort(all(ys));
            for (int k = 0; k < sz(ys); k += 2) iv.emplace_back(ys[k], ys[k+1]);
        }
        sort(all(iv));
        double last = -1e300;
        for (auto [l, r] : iv) {
            l = max(l, last); last = max(last, r);
            if (l >= r) continue;
            res[0] += (r-l)*w/2; res[1] += x*(r-l)*w/2; res[2] += (r*r-l*l)/2*w/2;
        }
    }
    return res;
}
