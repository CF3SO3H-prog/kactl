#include "../utilities/template.h"

#include "../../content/number-theory/ModularArithmetic.h"
#include "../../content/data-structures/Matrix.h"
int main() {
	// usage example verbatim
	Matrix<Mod, 3> A;
	A.d = {{{{1,2,3}}, {{4,5,6}}, {{7,8,9}}}};
	array<Mod, 3> vec = {1,2,3};
	ll N = 1000000007;
	vec = (A^N) * vec;
	// compare with brute force (ll matrix, reduce each step) for small exponents
	mt19937 rng(5);
	rep(it,0,500) {
		ll a[3][3], v[3]; rep(i,0,3) { v[i] = rng()%100 - 50; rep(j,0,3) a[i][j] = rng()%100 - 50; }
		Matrix<Mod,3> M; array<Mod,3> w;
		rep(i,0,3) { w[i] = v[i]; rep(j,0,3) M.d[i][j] = a[i][j]; }
		int e = int(rng() % 40);
		auto r = (M^e) * w;
		ll cur[3]; rep(i,0,3) cur[i] = ((v[i]%mod)+mod)%mod;
		rep(s,0,e) { ll nx[3] = {}; rep(i,0,3) rep(j,0,3) nx[i] = ((nx[i] + (a[i][j]%mod+mod)%mod * cur[j]) % mod); rep(i,0,3) cur[i]=nx[i]; }
		rep(i,0,3) assert(r[i].x == cur[i]);
	}
	Mod x = 5; x += 15; assert(x.x == 3); x -= 4; assert(x.x == 16); x *= 2; assert(x.x == 15);
	assert(Mod().x == 0 && Mod(-1).x == 16);
	cout << "Tests passed!" << endl;
}
