/**
 * Author: Claude
 * Date: 2026-12-31
 * License: CC0
 * Source: folklore
 * Description: Visits every vertex once as the centroid of its remaining component (which has \texttt{tot} vertices).
 * \texttt{dfs} finds the centroid in one pass: it is the first finished vertex with a subtree of at least \texttt{tot}/2 vertices.
 * Every vertex is in at most $\log_2 n + 1$ components.
 * Usage: Centroids cd(adj); // adj is a tree
 * Time: O(n \log n)
 * Status: stress-tested
 */
#pragma once

struct Centroids {
	vvi& adj; int tot; vi s, done; // tot: size of the component
	Centroids(vvi& adj) : adj(adj), tot(sz(adj)),
		s(tot, tot), done(tot) { solve(0); }
	int dfs(int at, int from) { // the centroid
		int c = -1; s[at] = 1;
		for (int to : adj[at]) if (to != from && !done[to])
			c = max(c, dfs(to, at)), s[at] += s[to];
		return c < 0 && 2*s[at] >= tot ? at : c;
	}
	void solve(int r) {
		tot = s[r]; int c = dfs(r, -1);
		dfs(c, -1), done[c] = 1; // s is now rooted at c
		// handle the paths through c here (skip done vertices)
		for (int to : adj[c]) if (!done[to]) solve(to);
	}
};
