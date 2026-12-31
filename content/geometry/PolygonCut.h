/**
 * Author: Ulf Lundstrom
 * Date: 2009-03-21
 * License: CC0
 * Source:
 * Description:\\
\begin{minipage}{75mm}
 Returns a vector with the vertices of a polygon with everything to the left of the line going from s to e cut away.
\end{minipage}
\begin{minipage}{15mm}
\vspace{-6mm}
\includegraphics[width=\textwidth]{content/geometry/PolygonCut}
\vspace{-6mm}
\end{minipage}
 * Usage:
 * 	vector<pt> p = ...;
 * 	p = polygonCut(p, pt{0,0}, pt{1,0});
 *  Use doubles
 * Status: tested but not extensively
 */
#pragma once

#include "GeoBoilerplate.h"

vector<pt> polygonCut(const vector<pt>& poly, pt s, pt e) {
	vector<pt> res;
	rep(i,0,poly.size()) {
		pt cur = poly[i], prev = i ? poly[i-1] : poly.back();
		auto a = ccw(s,e, cur), b = ccw(s,e, prev);
		if ((a < 0) != (b < 0))
			res.push_back(cur + (prev - cur) * (a / (a - b)));
		if (a < 0)
			res.push_back(cur);
	}
	return res;
}
