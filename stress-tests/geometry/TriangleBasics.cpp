#include "../utilities/template.h"

#include "../../content/geometry/TriangleBasics.h"
#include "../../content/geometry/lineDistance.h"

mt19937 rng(7);
double rd(double lo, double hi) { return uniform_real_distribution<double>(lo, hi)(rng); }
P rp(double r = 100) { return P(rd(-r, r), rd(-r, r)); }
void chk(bool b, const char* what) { if (!b) { cout << "FAIL " << what << endl; exit(1); } }
bool near(double a, double b, double e = 1e-6) { return abs(a - b) <= e * max(1.0, abs(b)); }
bool nearP(P a, P b, double e = 1e-6) { return (a - b).dist() <= e * max(1.0, b.dist()); }

int main() {
	rep(it, 0, 200000) {
		P A = rp(), B = rp(), C = rp();
		double area2 = abs((B - A).cross(C - A));
		if (area2 < 1) continue;
		double a = (B - C).dist(), b = (C - A).dist(), c = (A - B).dist();
		// angle
		P u = B - A, v = C - A;
		double ac = acos(u.dot(v) / u.dist() / v.dist());
		chk(near(angle(u, v), ac, 1e-6), "angle vs acos");
		chk(near(abs(sangle(u, v)), angle(u, v)), "sangle abs");
		chk((sangle(u, v) > 0) == (u.cross(v) > 0), "sangle sign");
		chk(near(angle(B, A, C), ac, 1e-6), "angle(a,b,c)");
		chk(near(angle(A, B, C) + angle(B, C, A) + angle(C, A, B), M_PI), "angle sum");
		// sides
		chk(near(sideAngle(a, b, c), angle(B, A, C)), "sideAngle");
		// projection
		chk(near(projLen(u, v), v.dist() * cos(ac)), "projLen");
		// bisectors
		P D = bisectFoot(A, B, C);
		chk(abs(lineDist(B, C, D)) < 1e-6, "foot on BC");
		chk(near(angle(B, A, D), angle(D, A, C)), "foot bisects");
		P w = bisector(u, v);
		chk(near(angle(u, w), angle(w, v)), "bisector dir");
		chk(near(angle(u, w) * 2, angle(u, v)), "bisector half");
		// incenter
		P I = incenter(A, B, C);
		double r = inradius(A, B, C);
		chk(near(abs(lineDist(A, B, I)), r) && near(abs(lineDist(B, C, I)), r) && near(abs(lineDist(C, A, I)), r), "incenter");
		chk(near(r, area2 / (a + b + c)), "inradius");
		P Ia = (A * -a + B * b + C * c) / (-a + b + c); // excenter comment
		double ra = abs(lineDist(B, C, Ia));
		chk(near(abs(lineDist(A, B, Ia)), ra, 1e-5) && near(abs(lineDist(C, A, Ia)), ra, 1e-5), "excenter");
		double Rc = ccRadius(A, B, C), p = (a + b + c) / 2;
		chk(near(ra, area2 / 2 / (p - a), 1e-5), "exradius");
		chk(near((ccCenter(A, B, C) - I).dist2(), Rc * (Rc - 2 * r), 1e-5), "euler OI");
		// centers
		P G = centroid(A, B, C), H = orthocenter(A, B, C), O = ccCenter(A, B, C);
		chk(nearP(G, (A + B + C) / 3), "centroid");
		double s = max({a, b, c, H.dist()});
		chk(abs((H - A).dot(B - C)) < 1e-6 * s * s && abs((H - B).dot(C - A)) < 1e-6 * s * s, "orthocenter");
		chk(nearP(H - O, (G - O) * 3, 1e-5), "euler line");
		// rotation
		double t = rd(-7, 7);
		P R = rotAround(B, A, t);
		chk(near((R - A).dist(), c) && near(cos(sangle(B - A, R - A)), cos(t)) && near(sin(sangle(B - A, R - A)), sin(t)), "rotAround");
		// third point
		P T = thirdPoint(A, B, b, a);
		chk(near((T - A).dist(), b) && near((T - B).dist(), a), "thirdPoint dist");
		chk((B - A).cross(T - A) > 0, "thirdPoint left");
		if ((B - A).cross(C - A) > 0) chk(nearP(T, C, 1e-5), "thirdPoint = C");
	}
	// degenerate: thirdPoint with touching circles, sideAngle with flat triangle
	P T = thirdPoint(P(0, 0), P(4, 0), 1, 3);
	chk(nearP(T, P(1, 0)), "touching");
	chk(sideAngle(2, 1, 1) == M_PI && sideAngle(0, 1, 1) == 0, "flat");
	// acos precision demo: tiny angle
	P u(1e6, 1), v(1e6, 2);
	chk(near(angle(u, v), 1e-6, 1e-9), "tiny angle");
	cout << "Tests passed!" << endl;
}
