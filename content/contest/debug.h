/**
 * Author: Claude, Jeroen Op de Beek
 * Date: 2026-12-31
 * License: CC0
 * Description: Optional debug print to stderr. Handles nested containers, pairs and
 * anything that works with cout.
 * Usage: DEB(x); // L12 x = {(1, 2), (3, 4)}
 * Status: tested
 */
#pragma once

template<class T> void pr(const T& x) {
    if constexpr (requires { x.first; }) { cerr << '('; pr(x.first); cerr << ", "; pr(x.second); cerr << ')'; }
    else if constexpr (requires { begin(x); } and !is_convertible_v<T,string>) {
        cerr << '{';
        for(int i=0; const auto& e : x) { if(i++) cerr << ", "; pr(e); }
        cerr << '}';
    } else cerr << x;
}
#define DEB(...) cerr << "L" << __LINE__ << " " << #__VA_ARGS__ << " = ", pr(__VA_ARGS__), cerr << endl
