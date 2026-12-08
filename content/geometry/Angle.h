/**
 * Author: Bui Dang Nguyen
 * Date: 2026-12-08
 * License: CC0
 * Source: Simon Lindholm's Angle, bqi343 AngleCmp
 * Description: Angle(v) is the direction of vector v, measured ccw from
 * the +x axis, in $[0, 2\pi)$. Compare angles with < and ==: exact, no
 * atan2, so equal angles stay equal. angle(A, B, C) is the angle ABC,
 * in $[0, \pi]$; angleFrom(u, v) is the ccw turn from u to v. .rad() is
 * the value in radians, for output. Works for Point<double> and
 * Point<ll> (exact for $|x|,|y| \le 10^9$).
 * Usage: sort(all(v), [](P a, P b) { return Angle(a) < Angle(b); });
 * if (angle(A, B, C) < angle(D, E, F)) ...
 * Status: stress-tested
 */
#pragma once

#include "Point.h"

template<class P> struct Angle {
	P d;
	Angle(P d) : d(d) {}
	int half() const { return d.y < 0 || (d.y == 0 && d.x < 0); } // >= pi
	bool operator<(Angle b) const {
		if (half() != b.half()) return half() < b.half();
		return (long double)d.x * b.d.y > (long double)d.y * b.d.x;
	}
	bool operator==(Angle b) const { return !(*this<b) && !(b<*this); }
	double rad() const {
		double a = atan2((double)d.y, (double)d.x);
		return a < 0 ? a + 2 * M_PI : a;
	}
};
template<class P> Angle<P> angle(P a, P b, P c) {
	P u = a - b, v = c - b;
	return Angle<P>(P(u.dot(v), abs(u.cross(v))));
}
template<class P> Angle<P> angleFrom(P u, P v) {
	return Angle<P>(P(u.dot(v), u.cross(v)));
}
