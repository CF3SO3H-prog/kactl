/**
 * Author: Simon Lindholm
 * Date: 2020-05-30
 * License: CC0
 * Source: https://en.wikipedia.org/wiki/Barrett_reduction
 * Description: Compute exactly $a \% b$ 1.5--3x faster than usual (more on older CPUs),
 * where $b$ is constant but not known at compile time. See ModularArithmetic.h for use in Mod.
 * Status: proven correct, stress-tested
 * Without the final subtraction, measured as 4x lower latency and 8x higher throughput
 * on an older CPU (2020); exact version 1.6x / 2.6x on a 2026 machine, see stress-test.
 * Details:
 * Before the final subtraction, the value lies in $[0, 2b)$; more precisely it
 * equals 0 only if $a = 0$, and otherwise lies in $[1, (1 + a/2^64) * b)$.
 */
#pragma once

typedef unsigned long long ull;
struct FastMod {
	ull b, m;
	FastMod(ull b) : b(b), m(-1ULL / b) {}
	ull reduce(ull a) { // a % b
		ull r = a - (ull)((__uint128_t(m) * a) >> 64) * b;
		return r < b ? r : r - b;
	}
};
