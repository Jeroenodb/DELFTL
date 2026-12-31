#pragma once
// Rank modulo a large prime. For small integer matrices this is the real rank.
int matrixRank(vector<vector<ll>> A, ll p = 1000000007) {
	int n = sz(A), m = n ? sz(A[0]) : 0, r = 0;
	rep(c,0,m) {
		int i = r;
		while (i < n && A[i][c] % p == 0) i++;
		if (i == n) continue;
		swap(A[i], A[r]);
		rep(j,r+1,n) { // cross-multiply, to not need inverses
			ll f = A[j][c], g = A[r][c];
			rep(k,0,m) A[j][k] = (A[j][k] * g - A[r][k] * f) % p;
		}
		r++;
	}
	return r;
}
