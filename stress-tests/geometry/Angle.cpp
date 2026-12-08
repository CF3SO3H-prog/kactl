#include "../utilities/template.h"

#include "../../content/geometry/Angle.h"

typedef Point<ll> P;
typedef Point<double> PD;
mt19937_64 rng(5);
ll ri(ll lo, ll hi) { return uniform_int_distribution<ll>(lo, hi)(rng); }
void chk(bool b, const char* what) { if (!b) { cout << "FAIL " << what << endl; exit(1); } }
typedef long double ld;
const ld PI = acosl(-1);
ld ang(P p) { ld a = atan2l((ld)p.y, (ld)p.x); return a < 0 ? a + 2 * PI : a; }
ld uang(P u, P v) { return atan2l(fabsl((ld)u.x * v.y - (ld)u.y * v.x), (ld)u.x * v.x + (ld)u.y * v.y); }
ld ccw(P a, P b) { ld d = ang(b) - ang(a); return d < 0 ? d + 2 * PI : d; }
int cmp(ld x, ld y) { return fabsl(x - y) < 1e-12 ? 0 : (x < y ? -1 : 1); }
P rp(ll r) { P p; do p = P(ri(-r, r), ri(-r, r)); while (p.x == 0 && p.y == 0); return p; }
PD toD(P p) { return PD((double)p.x, (double)p.y); }
typedef __int128 L;
int exactCmp(L ax, L ay, L bx, L by) {
	auto low = [](L x, L y) { return y < 0 || (y == 0 && x < 0); };
	if (low(ax, ay) != low(bx, by)) return low(ax, ay) ? 1 : -1;
	L c = ax * by - ay * bx; return c > 0 ? -1 : c < 0;
}
int sg(bool lt, bool eq) { return eq ? 0 : lt ? -1 : 1; }

int main() {
	rep(it, 0, 300000) {
		ll R = it % 2 ? 3 : 20;
		P a = rp(R), b = rp(R), c = rp(R), o = rp(R), o2 = rp(R);
		int w = cmp(ang(a), ang(b));
		chk(sg(Angle(a) < Angle(b), Angle(a) == Angle(b)) == w, "Angle ll");
		chk(sg(Angle(toD(a)) < Angle(toD(b)), Angle(toD(a)) == Angle(toD(b))) == w, "Angle double");
		chk(cmp(Angle(a).rad(), ang(a)) == 0, "rad");
		ld f = ccw(a, b); if (f >= 2 * PI - 1e-12) f = 0;
		chk(cmp(angleFrom(a, b).rad(), f) == 0, "angleFrom");
		// angle(A,B,C) vs angle(D,E,F); B = o, E = o2
		P A = o + a, C = o + b, D = o2 + c, F = o2 + rp(R);
		if (A == o || C == o || D == o2 || F == o2) continue;
		chk(cmp(angle(A, o, C).rad(), uang(a, b)) == 0, "angle rad");
		int w2 = cmp(uang(A - o, C - o), uang(D - o2, F - o2));
		chk(sg(angle(A, o, C) < angle(D, o2, F), angle(A, o, C) == angle(D, o2, F)) == w2, "angle cmp ll");
		chk(sg(angle(toD(A), toD(o), toD(C)) < angle(toD(D), toD(o2), toD(F)),
			angle(toD(A), toD(o), toD(C)) == angle(toD(D), toD(o2), toD(F))) == w2, "angle cmp double");
	}
	const ll M = 1000000000;
	rep(it, 0, 1000000) {
		P a = rp(2 * M), b = it % 3 ? rp(2 * M) : a * ri(-1, 1) + P(ri(-1, 1), ri(-1, 1));
		if (b.x == 0 && b.y == 0) continue;
		chk((Angle(a) < Angle(b)) == (exactCmp(a.x, a.y, b.x, b.y) < 0), "exact 1e9");
		chk((Angle(a) == Angle(b)) == (exactCmp(a.x, a.y, b.x, b.y) == 0), "exact eq 1e9");
		// angle() at 1e9 coordinates: never the wrong order
		P A = rp(M), B = rp(M), C = rp(M), D = rp(M), E = rp(M), F = rp(M);
		if (A == B || C == B || D == E || F == E) continue;
		auto x = angle(A, B, C), y = angle(D, E, F);
		int e = exactCmp(x.d.x, x.d.y, y.d.x, y.d.y);
		if (x < y) chk(e < 0, "order 1e9");
		if (y < x) chk(e > 0, "order 1e9 b");
	}
	rep(it, 0, 300000) { // same angle at different scales stays equal
		P a = rp(3), b = rp(3), o = rp(M / 2);
		ll k1 = ri(1, M / 3), k2 = ri(1, M / 3);
		chk(angle(o + a * k1, o, o + b * k2) == angle(a, P(0, 0), b), "twins");
	}
	vector<P> v; rep(i, 0, 100) v.push_back(rp(5));
	sort(all(v), [](P a, P b) { return Angle(a) < Angle(b); });
	rep(i, 1, sz(v)) chk(ang(v[i - 1]) <= ang(v[i]) + 1e-15, "sort");
	cout << "Tests passed!" << endl;
}
