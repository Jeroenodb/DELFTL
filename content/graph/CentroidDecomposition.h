/**
 * Author: Claude
 * Date: 2026-12-31
 * License: CC0
 * Source: folklore
 * Description: Visits every vertex once as the centroid of its remaining component (which has $n$ vertices).
 * \texttt{dfs} finds the centroid in one pass: it is the first finished vertex with a subtree of at least $n/2$ vertices.
 * Every vertex is in at most $\log_2 n + 1$ components.
 * Usage: sz.resize(n), done.resize(n); solve(0, n);
 * Time: O(n \log n)
 * Status: stress-tested
 */
#pragma once

vvi adj; vi sz, done;
void solve(int r, int n) { // n: size of the component of r
	int c = -1;
	auto dfs = [&](auto&& f, int at, int from) -> int {
		sz[at] = 1;
		for (int u : adj[at]) if (u != from && !done[u])
			sz[at] += f(f, u, at);
		if (c < 0 && 2*sz[at] >= n) c = at;
		return sz[at];
	};
	dfs(dfs, r, -1), done[c] = 1;
	// handle the paths through c here (skip done vertices)
	for (int u : adj[c]) if (!done[u])
		solve(u, sz[u] < sz[c] ? sz[u] : n - sz[c]);
}
