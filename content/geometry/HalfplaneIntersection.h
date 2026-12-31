/**
 * Author: Jeroen Op de Beek
 * Date: 2025-08-26
 * License: CC0
 * Description: Calculates the intersection of $n$ halfplanes.
 * Set PT and G to ll, coordinates up to 1e9. Can handle collinear halfplanes.
 * Returns \{\} if the intersection has zero area.
 * Bounding box of [-oo,oo] x [-oo,oo] is added to halfplanes.
 * Time: O(n \log n)
 * Status: tested on acmicpc.net, stress-tested
 */
#pragma once

#include "GeoBoilerplate.h"
bool polarcomp(const pt& a, const pt& b) {
    if(comp(0,a)!=comp(0,b)) return comp(a,b);
    return cross(a,b)>0;
}
struct line {
    pt p; // for line-line intersection, see math chapter.
    ll c; // halfplane: x s.t. in(p,x)<=c
    line(pt l, pt r) { // halfplane is to the left of segment l->r
        p = (r-l)*pt{0,-1};
        p /= gcd(p.X,p.Y); // normalize vector for easier parallel plane handling
        c = in(l,p);
    }
    bool operator<(const line& o) const {
        if(p==o.p) return c<o.c;
        return polarcomp(p,o.p);
    }
};
typedef __int128 bi; // need O(A^4), too big too fit in long long
bool ok(line d, line e, line f) { // 3x3 determinant with rows (p.X,p.Y,c)
    return (bi)d.c*cross(e.p,f.p) + (bi)e.c*cross(f.p,d.p) + (bi)f.c*cross(d.p,e.p) > 0;
} // for non-strict inequalities, use >=0
vector<line> halfplaneintersection(vector<line> hp) {
    pt at(1e9,1e9); // bounding box infinity = 1e9
    rep(i,0,4) {
        pt to = at*pt{0,1};
        hp.push_back(line{at,to});
        at=to;
    }
    sort(all(hp)); // if already sorted, can remove.
    deque<line> h;
    for(auto l : hp) {
        if(sz(h) and h.back().p==l.p) continue;
        while(sz(h)>1 and !ok(h.end()[-2], h.back(), l)) h.pop_back();
        h.push_back(l);
    }
    while(sz(h)>2) {
        if(!ok(h.end()[-2],h.back(),h[0])) h.pop_back();
        else if(!ok(h.back(),h[0],h[1])) h.pop_front();
        else break;
    }
    rep(i,0,sz(h))
        if(cross(h[i].p,h[(i+1)%sz(h)].p)<=0) return {};
    return {all(h)};
}
