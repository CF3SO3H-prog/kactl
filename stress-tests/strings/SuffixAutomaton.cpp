#include "../utilities/template.h"

#include "../../content/strings/SuffixAutomaton.h"

int main() {
	mt19937 rng(1);
	rep(it,0,3000) {
		int n = rng() % 30, al = rng() % 3 + 1;
		string s(n, 'a');
		for (char& c : s) c = char('a' + rng() % al);
		SuffixAutomaton sa;
		for (char c : s) sa.add(c - 'a');
		sa.count();
		auto& t = sa.t;
		assert(sz(t) <= (n < 3 ? n + 1 : 2 * n - 1));
		map<string, int> occ;
		rep(i,0,n) rep(j,i+1,n+1) occ[s.substr(i, j - i)]++;
		ll d = 0;
		rep(v,1,sz(t)) d += t[v].len - t[t[v].link].len;
		assert(d == sz(occ));
		for (auto& [w, c] : occ) {
			int v = 0;
			for (char ch : w) { v = t[v].nx[ch - 'a']; assert(v); }
			assert(t[v].cnt == c);
			assert(t[v].first == int(s.find(w) + sz(w)) - 1);
			assert(t[t[v].link].len < sz(w) && sz(w) <= t[v].len);
		}
		// non-substrings are rejected
		rep(k,0,20) {
			string w(rng() % 6 + 1, 'a');
			for (char& c : w) c = char('a' + rng() % al);
			int v = 0; bool ok = true;
			for (char ch : w) if (!(v = t[v].nx[ch - 'a'])) { ok = false; break; }
			assert(ok == occ.count(w));
		}
	}
	cout << "Tests passed!" << endl;
}
