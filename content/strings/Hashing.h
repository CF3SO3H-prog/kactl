/**
 * Author: Simon Lindholm
 * Date: 2015-03-15
 * License: CC0
 * Source: own work
 * Description: Arithmetic mod $2^{64}-1$ for polynomial hashing: $h_{i+1} = h_i C + s_i$,
 *  hash of $[a,b)$ is $h_b - h_a C^{b-a}$. Survives anti-hash tests (Thue--Morse);
 *  use \texttt{typedef ull H;} instead if tests are random.
 * Status: stress-tested
 */
#pragma once

typedef uint64_t ull;
struct H {
	ull x; H(ull x=0) : x(x) {}
	H operator+(H o) { return x + o.x + (x + o.x < x); }
	H operator-(H o) { return *this + ~o.x; }
	H operator*(H o) { auto m = (__uint128_t)x * o.x;
		return H((ull)m) + (ull)(m >> 64); }
	ull get() const { return x + !~x; }
	bool operator==(H o) const { return get() == o.get(); }
	bool operator<(H o) const { return get() < o.get(); }
};
static const H C = (ll)1e11+3; // (order ~ 3e9; random also ok)
