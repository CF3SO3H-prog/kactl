/**
 * Author: Bui Dang Nguyen
 * Date: 2026-12-08
 * License: CC0
 * Source: basic geometry
 * Description: Elementary geometry on Point<double>. Angles via atan2 of
 * cross and dot, never acos(dot/len) (inaccurate near 0 and $\pi$).
 * a, b, c are the side lengths opposite A, B, C.
 * Status: stress-tested
 */
#pragma once

#include "circumcircle.h"

double angle(P u, P v) { return atan2(abs(u.cross(v)), u.dot(v)); }
double sangle(P u, P v) { return atan2(u.cross(v), u.dot(v)); }
// angle ABC in [0,pi]; sangle: ccw from u to v, in (-pi,pi]
double angle(P a, P b, P c) { return angle(a - b, c - b); }
double projLen(P u, P v) { return u.dot(v) / u.dist(); } // v onto u
P bisector(P u, P v) { return u.unit() + v.unit(); } // 0 if u=-v
// foot of the bisector from A on BC: BD/DC = c/b
P bisectFoot(P A, P B, P C) {
	double b = (C-A).dist(), c = (B-A).dist();
	return (B * b + C * c) / (b + c);
}
P incenter(P A, P B, P C) { // excenter at A: negate a
	double a = (B-C).dist(), b = (C-A).dist(), c = (A-B).dist();
	return (A * a + B * b + C * c) / (a + b + c);
}
double inradius(P A, P B, P C) { return abs((B-A).cross(C-A)) /
	((B-C).dist() + (C-A).dist() + (A-B).dist()); }
P centroid(P A, P B, P C) { return (A + B + C) / 3; }
P orthocenter(P A, P B, P C) { return A+B+C - ccCenter(A,B,C)*2; }
P rotAround(P p, P c, double t) { return c + (p - c).rotate(t); }
// angle opposite side a, from the three side lengths
double sideAngle(double a, double b, double c) {
	return acos(clamp((b*b + c*c - a*a) / (2*b*c), -1.0, 1.0));
}
// C left of AB with |AC| = b, |BC| = a (mirror: perp()*-1)
P thirdPoint(P A, P B, double b, double a) {
	P d = B - A; double c = d.dist(), x = (b*b + c*c - a*a) / (2*c);
	return A + (d * x + d.perp() * sqrt(max(0.0, b*b - x*x))) / c;
}
