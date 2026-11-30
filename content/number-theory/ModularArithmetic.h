/**
 * Author: Lukas Polacek, Joshua Andersson
 * Date: 2009-09-28
 * License: CC0
 * Source: folklore
 * Description: Modular arithmetic. {\tt mod} may be a compile-time constant or a
 * runtime variable ({\tt ll mod;}, set before use). Assumes {\tt mod} is a prime
 * $< 2^{31}$ (division uses Fermat). Works as $T$ in Matrix.h.
 * Runtime mod is $\sim$1.7x faster with FastMod.h: add a global {\tt FastMod fm(1);},
 * set {\tt fm = FastMod(mod)} along with mod, and use {\tt ll(fm.reduce(x * b.x))} in operator*.
 */
#pragma once

const ll mod = 17; // change, or `ll mod;` to set at runtime
struct Mod {
	ll x;
	Mod(ll y = 0) : Mod(y%mod+mod,0){}
	Mod(ll y,int) : x(y<mod?y:y-mod){}
	Mod operator+(Mod b) const { return {x + b.x,0}; }
	Mod operator-(Mod b) const { return {x - b.x + mod,0}; }
	Mod operator*(Mod b) const { return {x * b.x % mod,0}; }
	Mod operator/(Mod b) const { return *this * (b ^ (mod - 2)); }
	Mod& operator+=(Mod b) { return *this = *this + b; }
	Mod& operator-=(Mod b) { return *this = *this - b; }
	Mod& operator*=(Mod b) { return *this = *this * b; }
	Mod operator^(ll e) const {
		if (!e) return 1;
		Mod r = *this ^ (e / 2); r = r * r;
		return e&1 ? *this * r : r;
	}
};
