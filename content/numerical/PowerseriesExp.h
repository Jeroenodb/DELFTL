/**
 * Author: Leon van der Waal
 * Date: 2024-03-21 
 * License: CC0
 * Description: Calculates $\exp(a) \bmod x^n$. $a[0]$ must be 0, inputs must be in [0, mod).
 * Time: $O(N \log N)$
 * Status: stress-tested
 */

#pragma once
#include "PowerseriesLog.h"

vl polyexp(vl a, int n){
    vl q = {1};
    a.resize(2*n);
    for (int i=2; i<2*n; i*=2){
        vl b = polylog(q,i);
        rep(j,0,i) b[j] = (mod+a[j]-b[j])%mod;
        b[0] = 1; // b = 1 + a - log(q)
        q = conv(q,b);
        q.resize(i);
    }
    q.resize(n);
    return q;
}
