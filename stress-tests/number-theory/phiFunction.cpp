#include "../utilities/template.h"

#include "../../content/number-theory/phiFunction.h"

int main() {
	sieve();
	rep(n,1,LIM) { // compare with trial division
		if (n > 200000 && n % 997) continue;
		int m = n, ph = n, mo = 1, l = n;
		for (int p = 2; p * p <= m; p++) if (m % p == 0) {
			l = min(l, p), ph -= ph / p, mo = -mo;
			int e = 0;
			while (m % p == 0) m /= p, e++;
			if (e > 1) mo = 0;
		}
		if (m > 1) l = min(l, m), ph -= ph / m, mo = -mo;
		assert(phi[n] == ph && mu[n] == mo);
		if (n > 1) assert(lp[n] == l);
	}
	assert(sz(pr) == 348513);
	cout << "Tests passed!" << endl;
}
