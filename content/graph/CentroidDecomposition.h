/**
 * Author: Claude
 * Date: 2026-12-31
 * License: CC0
 * Source: folklore
 * Description: Visits every vertex once as the centroid of its remaining component (which has $n$ vertices).
 * \texttt{dfs} finds the centroid in one pass: it is the first finished vertex with a subtree of at least $n/2$ vertices.
 * Every vertex is in at most $\log_2 n + 1$ components.
 * Usage: Centroids cd(adj); // adj is a tree
 * Time: O(n \log n)
 * Status: stress-tested
 */
#pragma once

struct Centroids {
	vvi& adj; vi s, done;
	Centroids(vvi& adj) : adj(adj), s(sz(adj)), done(s) {
		solve(0, sz(adj));
	}
	int dfs(int at, int from, int n) { // the centroid
		int c = -1; s[at] = 1;
		for (int to : adj[at]) if (to != from && !done[to])
			c = max(c, dfs(to, at, n)), s[at] += s[to];
		return c < 0 && 2*s[at] >= n ? at : c;
	}
	void solve(int r, int n) { // n: size of the component of r
		int c = dfs(r, -1, n); done[c] = 1;
		// handle the paths through c here (skip done vertices)
		for (int to : adj[c]) if (!done[to])
			solve(to, s[to] < s[c] ? s[to] : n - s[c]);
	}
};
