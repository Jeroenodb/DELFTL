/**
 * Author: Oleksandr Bacherikov, chilli
 * Date: 2019-05-05
 * License: Boost Software License
 * Source: https://codeforces.com/blog/entry/48868
 * Description: Returns the two points with max distance on a convex hull (ccw,
 * no duplicate/collinear points).
 * Time: O(n)
 * Status: stress-tested, tested on kattis:roberthood
 */
#pragma once
#include "GeoBoilerplate.h"

array<pt, 2> hullDiameter(vector<pt> S) {
	int n = sz(S), j = n < 2 ? 0 : 1;
	pair<G, array<pt, 2>> res({0, {S[0], S[0]}});
	rep(i,0,j)
		for (;; j = (j + 1) % n) {
			if(res.first < norm(S[i] - S[j])) res = {norm(S[i] - S[j]), {S[i], S[j]}};
			if (cross(S[(j + 1) % n] - S[j],S[i + 1] - S[i]) >= 0)
				break;
		}
	return res.second;
}
