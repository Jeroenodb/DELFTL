/**
 * Author: Claude, Jeroen Op de Beek
 * Date: 2026-12-31
 * License: CC0
 * Source: folklore. Same technique (vertex stack, one node per block) as https://oi-wiki.org/graph/block-forest/
 * Description: Splits the edges of an undirected graph into biconnected components (blocks):
 * two edges are in the same block iff they lie on a common simple cycle. Each edge is in one block, but
 * a vertex can be in several. The forest \texttt{t} connects each block (squares, numbered from $n$ on) to its vertices (0..n-1) by the dashed edges.
 *
 * \centerline{\includegraphics[width=.9\columnwidth]{content/graph/BlockCutTree}}
 * \begin{shortlist}
 *   \item \texttt{t[v]}: blocks of vertex v. It is a cut vertex iff there is more than one.
 *   \item \texttt{t[b]}: vertices of block b. \texttt{t[b][0]} is closest to the root, the lowest-numbered vertex of the component. If b is a cycle, they are in cycle order.
 *   \item \texttt{e[b]}: indices of the edges in block b. If there is only one, it is a bridge.
 *   \item The simple paths from a to b visit exactly the vertices in the blocks between a and b in \texttt{t}.
 *   \item The graph can be disconnected (one tree per component) and have multi-edges. Isolated vertices and self loops are in no block.
 * \end{shortlist}
 * Usage: vector<array<int,2>> es = {{0,1},{1,2}};
 *  BlockCut bc(n, es);
 * Time: O(E + V)
 * Status: stress-tested
 */
#pragma once

struct BlockCut {
	vvi g, t, e; vi num, st; int T = 0;
	BlockCut(int n, auto& es) : g(n), t(n), num(n) {
		for (auto [u,v] : es) g[u].push_back(v), g[v].push_back(u);
		rep(v,0,n) if (!num[v]) dfs(v), st.clear();
		e.resize(sz(t));
		rep(i,0,sz(es)) {
			auto [u, v] = es[i];
			if (num[u] < num[v]) swap(u, v);
			if (u != v) e[t[u].back()].push_back(i);
		}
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
};
