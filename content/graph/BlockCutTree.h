/**
 * Author: Jeroen Op de Beek
 * Date: 2025-07-24
 * License: CC0
 * Source: folklore
 * Description: Finds the biconnected components (blocks) and the cut vertices,
 *  builds a tree on the blocks and cut vertices. 
 *  tree(n+\#blocks) forms the tree (0...n-1 for cut vertices, rest for bicon), some adjacency lists are empty.
 *  bie(\#blocks) gives the edge ids belonging to each block, wrt input order.
 *  biv(\#blocks) non-cut vertices belonging to this block.
 *  bid(n) is a block this vertex is part of, or -1 for isolated vertices, which are in no block.
 * Usage:
 *  vector<array<int,2>> es = {{0,1},{1,2},{0,2},{2,3}};
 *  blockcut bc(4,es);
 * Time: O(E + V)
 * Status: stress-tested
 */
#pragma once

#include "BiconnectedComponents.h"

#define eb(...) emplace_back(__VA_ARGS__)
struct blockcut {
	vvi tree, bie, biv;
	vi bid;
	blockcut(int n, auto& es) : tree(n), bid(n,-1) {
		ed.assign(n,{});
		rep(eid,0,sz(es)) {
			auto [u,v] = es[eid];
			ed[u].eb(v,eid);
			ed[v].eb(u,eid);
		}
		bicomps([&](vi id) {
			int T = sz(bie);
			bie.eb(id);
			for(int i : id) for(int w : es[i])
				if(bid[w]!=T) bid[w]=T, tree[w].eb(T+n);
		});
		biv.resize(sz(bie)), tree.resize(n+sz(bie));
		rep(v,0,n) {
			if(sz(tree[v])==1) biv[bid[v]].eb(v), tree[v].clear();
			for(int b : tree[v]) tree[b].eb(v);
		}
	}
};
