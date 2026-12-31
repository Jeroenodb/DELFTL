/**
 * Author: Simon Lindholm. access() fixed by Jeroen Op de Beek (from OCPC), shortened by Claude. Immediate reversal as in https://www.cnblogs.com/flashhu/p/8324551.html
 * Date: 2016-07-25
 * Source: https://github.com/ngthanhtrung23/ACM_Notebook_new/blob/master/DataStructure/LinkCutTree.h
 * Description: Represents a forest of unrooted trees. You can add and remove
 * edges (as long as the result is still a forest), and check whether
 * two nodes are in the same tree.
 * \begin{shortlist}
 *   \item Path from u to v: \texttt{makeRoot(u), access(v), v->splay()}. Then the splay tree of v is exactly this path,
 *     in order. Keep e.g. sums up to date in \texttt{fix()} and read them from v.
 *   \item Change a value: \texttt{v->splay()}, change it, \texttt{v->fix()}.
 *   \item Root of v: \texttt{access(v)->first()}. LCA: the result of \texttt{access(v)} after \texttt{access(u)}.
 *   \item \texttt{link(u,v)} keeps the root of v; \texttt{cut(u,v)} makes u and v roots.
 *   \item If the order matters (e.g. hashes), also keep the value of the reversed path in \texttt{fix()}, and swap the two in \texttt{rev()}.
 * \end{shortlist}
 * Time: All operations take amortized O(\log N).
 * Status: stress-tested, including paths, roots and LCA
 */
#pragma once

struct Node { // Splay tree. Root's pp contains tree's parent.
	Node *p = 0, *pp = 0, *c[2];
	bool flip = 0;
	Node() { c[0] = c[1] = 0; fix(); }
	void fix() {
		if (c[0]) c[0]->p = this;
		if (c[1]) c[1]->p = this;
		// (+ update sum of subtree elements etc. if wanted)
	}
	void rev() { flip ^= 1; swap(c[0], c[1]); }
	void pushFlip() {
		if (flip) for (Node* x : c) if (x) x->rev();
		flip = 0;
	}
	int up() { return p ? p->c[1] == this : -1; }
	void rot(int i, int b) {
		int h = i ^ b;
		Node *x = c[i], *y = b == 2 ? x : x->c[h], *z = b ? y : x;
		if ((y->p = p)) p->c[up()] = y;
		c[i] = z->c[i ^ 1];
		if (b < 2) {
			x->c[h] = y->c[h ^ 1];
			y->c[h ^ 1] = x;
		}
		z->c[i ^ 1] = this;
		fix(); x->fix(); y->fix();
		if (p) p->fix();
		swap(pp, y->pp);
	}
	void splay() { /// Splay this up to the root. Always finishes without flip set.
		for (pushFlip(); p; ) {
			if (p->p) p->p->pushFlip();
			p->pushFlip(); pushFlip();
			int c1 = up(), c2 = p->up();
			if (c2 == -1) p->rot(c1, 2);
			else p->p->rot(c2, c1 != c2);
		}
	}
	Node* first() { /// Return the min element of the subtree rooted at this, splayed to the top.
		pushFlip();
		return c[0] ? c[0]->first() : (splay(), this);
	}
};

struct LinkCut {
	vector<Node> node;
	LinkCut(int N) : node(N) {}

	void link(int u, int v) { // add an edge (u, v)
		assert(!connected(u, v));
		makeRoot(&node[u]);
		node[u].pp = &node[v];
	}
	void cut(int u, int v) { // remove an edge (u, v)
		Node *x = &node[u], *top = &node[v];
		makeRoot(top); x->splay();
		assert(top == (x->pp ?: x->c[0]));
		if (x->pp) x->pp = 0;
		else {
			x->c[0] = top->p = 0;
			x->fix();
		}
	}
	bool connected(int u, int v) { // are u, v in the same tree?
		Node* nu = access(&node[u])->first();
		return nu == access(&node[v])->first();
	}
	void makeRoot(Node* u) { /// Move u to root of represented tree.
		access(u);
		u->splay();
		u->rev();
	}
	Node* access(Node* u) { /// Move u to root aux tree. Return the root of the root aux tree.
		Node* last = 0;
		for (; u; u = u->pp) {
			u->splay();
			if (u->c[1]) u->c[1]->p = 0, u->c[1]->pp = u;
			u->c[1] = last; u->fix();
			if (last) last->pp = 0;
			last = u;
		}
		return last;
	}
};
