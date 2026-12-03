/**
 * Author: Bui Dang Nguyen
 * Date: 2026-11-29
 * License: CC0
 * Source: https://cp-algorithms.com/string/suffix-automaton.html
 * Description: Minimal DFA of all substrings of $s$; add(c) appends online.
 *  State $v$ = strings with equal end-position sets, of lengths (len[link], len].
 *  Suffix links form the suffix tree of reversed $s$. nx[c] = 0 means no edge.
 *  \#distinct substrings $= \sum_{v>0}$ len[v]$-$len[link[v]].
 *  After count(), cnt[v] = \#occurrences of each string of $v$.
 *  first[v] = end index of the earliest occurrence of $v$'s strings.
 * Time: $O(N)$ amortized; count() is $O(N \log N)$.
 * Status: stress-tested
 */
#pragma once

struct SuffixAutomaton {
	struct Node { int len, link, cnt, first; array<int, 26> nx{}; };
	vector<Node> t{{0, -1, 0, -1}}; int last = 0;
	void add(int c) {
		int p = last, cur = last = sz(t);
		t.push_back({t[p].len + 1, 0, 1, t[p].len});
		for (; p != -1 && !t[p].nx[c]; p = t[p].link) t[p].nx[c] = cur;
		if (p == -1) return;
		int q = t[p].nx[c], cl = sz(t);
		if (t[p].len + 1 == t[q].len) { t[cur].link = q; return; }
		t.push_back({t[p].len + 1, t[q].link, 0, t[q].first, t[q].nx});
		for (; p != -1 && t[p].nx[c] == q; p = t[p].link) t[p].nx[c] = cl;
		t[q].link = t[cur].link = cl;
	}
	void count() {
		vi o(sz(t)); iota(all(o), 0);
		sort(all(o), [&](int a, int b) { return t[a].len > t[b].len; });
		for (int v : o) if (v) t[t[v].link].cnt += t[v].cnt;
	}
};
