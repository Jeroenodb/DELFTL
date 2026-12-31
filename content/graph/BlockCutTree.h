/**
 * Author: Claude, Jeroen Op de Beek
 * Date: 2026-12-31
 * License: CC0
 * Source: folklore. Same technique (vertex stack, one node per block) as https://oi-wiki.org/graph/block-forest/
 * Description: Finds the biconnected components (blocks), cut vertices and bridges of an undirected
 * graph, given as adjacency list. Multi-edges and disconnected graphs are allowed.
 * Being biconnected is a relation on edges, not on vertices: two edges are in the same block iff
 * they lie on a common simple cycle. Each edge is in exactly one block, but a vertex can be in several.
 * t is a forest with nodes 0..n-1 for the vertices and one node from n on for each block, connected to all
 * vertices in the block. All paths alternate between vertices and blocks.
 *  \begin{itemize*}
 *    \item v is a cut vertex iff sz(t[v]) > 1. Isolated vertices are in no block.
 *    \item block(u,v) is the block of edge (u,v), not for self loops. A bridge is the only edge in its block.
 *    \item t[b][0] is the vertex of block b closest to the root, which is the lowest-numbered vertex of
 *      each component. If block b is a cycle, t[b] is in the order of the cycle.
 *    \item Vertices that lie on some simple path from a to b: all in the blocks on the path in t.
 *  \end{itemize*}
 * Usage: BlockCut bc(g); // vvi g
 *  vvi ids(sz(bc.t)); // edge indices for each block
 *  rep(i,0,sz(es)) { auto [u,v] = es[i];
 *    if (u != v) ids[bc.block(u,v)].push_back(i); }
 * Time: O(E + V)
 * Status: stress-tested
 */
#pragma once

struct BlockCut {
	vvi &g, t; vi num, st; int T = 0;
	BlockCut(vvi& g) : g(g), t(sz(g)), num(sz(g)) {
		rep(v,0,sz(g)) if (!num[v]) dfs(v), st.clear();
	}
	int dfs(int v) {
		int low = num[v] = ++T; st.push_back(v);
		for (int u : g[v]) if (num[u]) low = min(low, num[u]);
		else {
			int up = dfs(u), b = sz(t), w = -1;
			low = min(low, up);
			if (up < num[v]) continue;
			t.push_back({v}), t[v].push_back(b);
			while (w != u) {
				w = st.back(), st.pop_back();
				t[b].push_back(w), t[w].push_back(b);
			}
		}
		return low;
	}
	int block(int u, int v) {
		return t[num[u] > num[v] ? u : v].back();
	}
};
