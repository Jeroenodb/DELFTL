#!/usr/bin/env python3
# Changes some listings like you would in a contest (other monoids, path and subtree
# queries), and writes them to build/variants/. run-all.sh runs this before the tests.
# It works on the current listings, and fails if a line that it changes is gone.
import os
os.chdir(os.path.dirname(os.path.abspath(__file__)) + '/../..')
R = 'content/'; O = 'build/variants/'
os.makedirs(O, exist_ok=True)
open(O+'affine.h', 'w').write('''#pragma once
const ll P = 998244353;
struct F { ll a = 1, b = 0; bool operator==(const F&) const = default; }; // x -> ax+b
F then(F f, F g) { return {f.a*g.a%P, (f.b*g.a + g.b)%P}; } // first f, then g
F power(F f, int n) { F r; for (; n; n /= 2, f = then(f, f)) if (n & 1) r = then(r, f); return r; }
''')
AFF = '#pragma once\n#include "affine.h"\n'
def cut(s,a,b,new):
    assert s.count(a)==1,a; i=s.index(a); j=s.index(b,i); return s[:i]+new+s[j:]
def rep(s,*prs):
    for a,b in prs: assert s.count(a)==1,(a,s.count(a)); s=s.replace(a,b)
    return s
# regular segment tree
s=open(R+'data-structures/SegmentTree.h').read()
s=rep(s,('typedef int T;','typedef F T;'),('const T unit = INT_MIN;','const T unit = {1, 0};'),('return max(a, b);','return then(a, b);'))
open(O+'seg.h','w').write(AFF+s.replace('#pragma once',''))
# lazy segment trees
l=open(R+'data-structures/LazySegmentTree.h').read().replace('#pragma once','')
def lazy(n,U,V): 
    x=cut(l,'    struct U {','    struct node {',U+V); open(O+n+'.h','w').write(AFF+x.replace('struct segtree','struct '+n).replace('segtree(','%s('%n))
lazy('affSet','struct U { bool on = 0; F f; void operator+=(U u) { if (u.on) *this = u; } };\n',
 'struct V { F f; int len = 0; V upd(U u) const { return u.on ? V{power(u.f, len), len} : *this; } V operator+(V o) const { return {then(f, o.f), len + o.len}; } };\n')
lazy('sumAff','struct U { F f; void operator+=(U u) { f = then(f, u.f); } };\n',
 'struct V { ll s = 0, len = 0; V upd(U u) const { return {(s*u.f.a + u.f.b*len)%P, len}; } V operator+(V o) const { return {(s+o.s)%P, len+o.len}; } };\n')
lazy('addMin','struct U { ll x = 0; void operator+=(U u) { x += u.x; } };\n',
 'struct V { ll mn = 1e18, cnt = 0; V upd(U u) const { return {mn+u.x, cnt}; } V operator+(V o) const { return {min(mn,o.mn), (mn<=o.mn)*cnt + (o.mn<=mn)*o.cnt}; } };\n')
lazy('flipRun','struct U { bool f = 0; void operator+=(U u) { f ^= u.f; } };\n', # longest run of ones, flip bits
 '''struct S { int p = 0, s = 0, b = 0; };
 struct V { S x[2]; int len = 0; V upd(U u) const { V r = *this; if (u.f) swap(r.x[0], r.x[1]); return r; }
  V operator+(V o) const { V r; r.len = len+o.len; rep(k,0,2) r.x[k] = {x[k].p == len ? len+o.x[k].p : x[k].p, o.x[k].s == o.len ? o.len+x[k].s : o.x[k].s, max({x[k].b, o.x[k].b, x[k].s+o.x[k].p})}; return r; } };\n''')
# link-cut tree
c=open(R+'graph/LinkCutTree.h').read().replace('#pragma once','')
FIX='		// (+ update sum of subtree elements etc. if wanted)\n'
# order dependent path composition, and path assignment as a second lazy tag
x=rep(c,('Node *p = 0, *pp = 0, *c[2];','Node *p = 0, *pp = 0, *c[2]; F x, fw, bw, z; int len = 1; bool on = 0;\n void set(F f) { x = z = f; on = 1; fw = bw = power(f, len); }'),
 (FIX,'		F l[2], r[2]; len = 1; if (c[0]) l[0] = c[0]->fw, l[1] = c[0]->bw, len += c[0]->len; if (c[1]) r[0] = c[1]->fw, r[1] = c[1]->bw, len += c[1]->len;\n fw = then(then(l[0], x), r[0]); bw = then(then(r[1], x), l[1]);\n'),
 ('swap(c[0], c[1]); }','swap(c[0], c[1]); swap(fw, bw); }'),
 ('		flip = 0;\n	}','		flip = 0;\n if (on) for (Node* y : c) if (y) y->set(z);\n on = 0;\n	}'))
open(O+'lctPath.h','w').write(AFF+x)
# subtree sums with virtual children
x=rep(c,('Node *p = 0, *pp = 0, *c[2];','Node *p = 0, *pp = 0, *c[2]; ll x = 0, virt = 0, s = 0;'),
 (FIX,'		s = x + virt + (c[0] ? c[0]->s : 0) + (c[1] ? c[1]->s : 0);\n'),
 ('if (u->c[1]) u->c[1]->p = 0, u->c[1]->pp = u;','if (u->c[1]) u->c[1]->p = 0, u->c[1]->pp = u, u->virt += u->c[1]->s;\n if (last) u->virt -= last->s;'),
 ('node[u].pp = &node[v];','access(&node[v]); node[v].splay(); node[u].pp = &node[v]; node[v].virt += node[u].s; node[v].fix();'),
 # x and top are in one path only after access
 ('makeRoot(top); x->splay();','makeRoot(top); access(x); x->splay();'))
open(O+'lctSub.h','w').write(x)
# centroid decomposition, with the comment filled in
x=rep(open(R+'graph/CentroidDecomposition.h').read(),('// handle the paths through c here (skip done vertices)','handle(adj, done, r, c, tot);'))
open(O+'centroids.h','w').write(x)
