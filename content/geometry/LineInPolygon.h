/**
 * Author: Claude
 * Date: 2026-12-31
 * License: CC0
 * Source: own idea; only the note in SegmentInPolygon.h is printed
 * Description: The parts of the line through a and b (a != b) that are inside a simple polygon, boundary included,
 * as maximal intervals in order. The polygon may be given in either direction.
 * Position t is the point a + (b-a)*t, so a is at 0 and b is at 1.
 * Points where the line only touches the polygon are not reported.
 * The side of the line is checked in G (exact for integers), the positions are doubles.
 * Usage: segmentInPolygon(poly, a, b);
 * Time: O(n \log n)
 * Status: stress-tested
 */
#pragma once

#include "GeoBoilerplate.h"

vector<pair<double, double>> lineInPolygon(vector<pt>& p, pt a, pt b) {
	vector<pair<double, int>> ev;
	rep(i,0,sz(p)) {
		pt u = p[i] - a, v = p[(i+1) % sz(p)] - a;
		G c = cross(b-a, u), e = cross(b-a, v), s = in(b-a, u), t = in(b-a, v);
		int f = ((c > 0) != (e > 0)) + 2*((c < 0) != (e < 0)); // left and right of the line
		// a vertex on the line gets the same position from both of its edges
		if (f) ev.push_back({(s + (t-s) * ((double)c / (c-e))) / norm(b-a), f});
	}
	sort(all(ev));
	vector<pair<double, double>> res;
	int now = 0;
	rep(i,0,sz(ev)) {
		int old = now;
		double x = ev[i].first;
		now ^= ev[i].second;
		while (i+1 < sz(ev) && ev[i+1].first == x) now ^= ev[++i].second;
		if (!old && now) res.push_back({x, x});
		if (old && !now) res.back().second = x;
	}
	return res;
}
bool segmentInPolygon(vector<pt>& p, pt a, pt b) {
	const double eps = 1e-9;
	for (auto [l, r] : lineInPolygon(p, a, b))
		if (l < eps && r > 1 - eps) return 1;
	return 0;
}
