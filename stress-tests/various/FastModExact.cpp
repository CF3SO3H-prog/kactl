#include "../utilities/template.h"

#include "../../content/various/FastMod.h"
int main() { mt19937_64 r(7);
	rep(it,0,2000) { ull b = it < 1000 ? r() % 100 + 1 : r() >> (r() % 64); if (!b) b = 1; FastMod fm(b);
		rep(k,0,2000) { ull a = k < 4 ? ~0ULL - k : r() >> (r() % 64); assert(fm.reduce(a) == a % b); } }
	cout << "Tests passed!" << endl; }
