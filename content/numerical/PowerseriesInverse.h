/**
 * Author: Leon van der Waal
 * Date: 12-10-2023
 * Description: Returns the first $n$ terms of the inverse of a generating function. Uses modular convolution. This version only requires convolution, not necessarily NTT.
 * Time: $O(n\log(n))$
 */

#pragma once
#include "NumberTheoreticTransform.h"

vl inverse(vl a, int n){
    vl b = {modpow(a[0],mod-2)};
    a.resize(2*n);
    for (int i=2; i<2*n; i*=2){
        vl k = conv(vl(a.begin(),a.begin()+i),b);
        for (ll& x : k) x = (mod-x)%mod;
        k[0] = 1; // k = 2 - a*b
        b = conv(k,b);
        b.resize(i);
    }
    b.resize(n);
    return b;
}
