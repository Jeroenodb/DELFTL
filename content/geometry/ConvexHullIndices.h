/**
 * Author: Stjepan Glavina, chilli, adapted by Claude
 * Date: 2026-12-31
 * License: Unlicense
 * Source: variant of ConvexHull.h, https://github.com/stjepang/snippets/blob/master/convex_hull.cpp
 * Description: Returns the indices of the points on the convex hull in
 * counter-clockwise order, including all points on the edges.
 * The points must be distinct. If all points are collinear, each index is
 * returned once, in sorted order.
 * For only the corners, use \texttt{<= 0}. Then duplicates are allowed (one arbitrary
 * index per corner), unless all points are equal.
 * The other hull functions need a hull with only the corners.
 * Time: O(n \log n)
 * Status: stress-tested
 */
#pragma once

#include "GeoBoilerplate.h"

vi hullIndices(const vector<pt>& p) {
	vi o(sz(p)), h;
	iota(all(o), 0);
	if (sz(p) < 2) return o;
	sort(all(o), [&](int a, int b) { return comp(p[a], p[b]); });
	rep(it,0,2) {
		int s = sz(h) + 2;
		for (int i : o) {
			while (sz(h) >= s &&
				ccw(p[h.end()[-2]],p[h.back()],p[i]) < 0) h.pop_back();
			h.push_back(i);
		}
		h.pop_back(), reverse(all(o));
	}
	h.resize(min(sz(h), sz(p))); // for collinear points
	return h;
}
