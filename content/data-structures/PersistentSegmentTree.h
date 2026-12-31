/**
 * Author: Claude
 * Date: 2026-12-31
 * License: CC0
 * Source: folklore
 * Description: Point add and range sum $[a, b)$ on every old version. \texttt{add} returns the new version; version 0 is all zeros.
 * Positions are in $[0, N)$, with $N \le 2^{30}$. Each \texttt{add} makes $\log_2 N + 1$ nodes of 16 bytes.
 * Usage: vi rt = {0}; // count i in [l,r) with a <= v[i] < b:
 *  for (int x : v) rt.push_back(add(rt.back(), x, 1));
 *  get(rt[r], a, b) - get(rt[l], a, b);
 * Time: O(\log N)
 * Status: stress-tested
 */
#pragma once

const int N = 1 << 20;
struct Node { int l, r; ll sum; };
vector<Node> t(1);

int add(int i, int p, ll x, int l = 0, int r = N) {
	Node a = t[i]; a.sum += x;
	int m = (l + r) / 2;
	if (r - l > 1) {
		if (p < m) a.l = add(a.l, p, x, l, m);
		else a.r = add(a.r, p, x, m, r);
	}
	return t.push_back(a), sz(t) - 1;
}
ll get(int i, int a, int b, int l = 0, int r = N) {
	if (!i || b <= l || r <= a) return 0;
	if (a <= l && r <= b) return t[i].sum;
	int m = (l + r) / 2;
	return get(t[i].l, a, b, l, m) + get(t[i].r, a, b, m, r);
}
