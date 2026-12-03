/**
 * Author: Ahmed Dardery, Bui Dang Nguyen
 * Date: 2026-12-03
 * License: CC0
 * Source: https://codeforces.com/blog/entry/13959, arXiv:1506.04862
 * Description: Eertree of a lowercase string. Node 0 = imaginary root (len $-1$),
 * 1 = empty string, [2, n) = palindromes s.substr(pos[i], len[i]), occurring freq[i]
 * times; fail = longest proper suffix palindrome, at[i] = longest one ending at $i$.
 * Series links sl skip runs of equal dif = len - len[fail]: $O(\log n)$ jumps to root.
 * minPartition: dp[i] = min \#palindromes covering $s[0, i)$ (sums mod $p$ to count).
 * Time: $O(n)$ build, $O(n \log n)$ minPartition
 * Status: stress-tested
 */
#pragma once

struct PalinTree {
	string s; vi fail, len, pos, freq, dif, sl, at;
	vector<array<int, 26>> nx; int n = 2;
	PalinTree(const string& t) : s(t), at(sz(t)) {
		fail = len = pos = freq = dif = sl = vi(sz(s) + 2);
		nx.resize(sz(s) + 2); len[0] = -1;
		rep(i,0,sz(s)) add(i);
		for (int v = n; --v > 1;) freq[fail[v]] += freq[v];
	}
	int get(int v, int i) {
		while (i <= len[v] || s[i - len[v] - 1] != s[i]) v = fail[v];
		return v;
	}
	void add(int i) {
		int c = s[i] - 'a', u = get(i ? at[i - 1] : 0, i);
		if (!nx[u][c]) {
			int v = n++;
			len[v] = len[u] + 2, pos[v] = i - len[u] - 1;
			fail[v] = len[v] == 1 ? 1 : nx[get(fail[u], i)][c];
			dif[v] = len[v] - len[fail[v]];
			sl[v] = dif[v] == dif[fail[v]] ? sl[fail[v]] : fail[v];
			nx[u][c] = v;
		}
		freq[at[i] = nx[u][c]]++;
	}
	vi minPartition() {
		vi dp(sz(s) + 1), ser(n);
		rep(i,0,sz(s)) {
			int& d = dp[i + 1] = INT_MAX;
			for (int v = at[i]; len[v] > 0; v = sl[v]) {
				ser[v] = dp[i + 1 - len[sl[v]] - dif[v]];
				if (dif[v] == dif[fail[v]]) ser[v] = min(ser[v], ser[fail[v]]);
				d = min(d, ser[v] + 1);
			}
		}
		return dp;
	}
};
