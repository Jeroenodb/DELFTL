/**
 * Author: chilli, Takanori MAEHARA
 * Date: 2019-11-02
 * License: CC0
 * Source: https://github.com/spaghetti-source/algorithm/blob/master/geometry/rectilinear_mst.cc
 * Description: Given N points, returns up to 4*N edges, which are guaranteed
 * to contain a minimum spanning tree for the graph with edge weights $w(p, q) =
 * |p.x - q.x| + |p.y - q.y|$. Edges are in the form (distance, src, dst). Use a
 * standard MST algorithm on the result to find the final MST.
 * Distances must fit in an \texttt{int}.
 * Time: O(N \log N)
 * Status: Stress-tested
 */
#pragma once
#include "GeoBoilerplate.h"

vector<array<int, 3>> manhattanMST(vector<pt> ps) {
	vi id(sz(ps));
	iota(all(id), 0);
	vector<array<int, 3>> edges;
	rep(k,0,4) {
		sort(all(id), [&](int i, int j) {
		     return ps[i].X+ps[i].Y < ps[j].X+ps[j].Y;});
		map<G, int> sweep;
		for (int i : id) {
			for (auto it = sweep.lower_bound(-ps[i].Y);
				        it != sweep.end(); sweep.erase(it++)) {
				int j = it->second;
				pt d = ps[i] - ps[j];
				if (d.Y > d.X) break;
				edges.push_back({int(d.Y + d.X), i, j});
			}
			sweep[-ps[i].Y] = i;
		}
		for (pt& p : ps) p = k & 1 ? pt(-p.X, p.Y) : pt(p.Y, p.X);
	}
	return edges;
}
