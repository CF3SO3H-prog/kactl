/**
 * Author: noshi91
 * Date: 2023-02-18
 * License: CC0
 * Source: https://noshi91.hatenablog.com/entry/2023/02/18/005856
 * Description: $dp[0] = 0$, $dp[i] = \min_{k < i} dp[k] + w(k, i)$ for Monge
 *  $w$ ($w(a,c) + w(b,d) \le w(a,d) + w(b,c)$ for $a \le b \le c \le d$).
 *  Works online: $w(k, \cdot)$ is only queried once $dp[k]$ is final.
 * Time: O(N \log N) calls to $w$
 * Status: stress-tested
 */
#pragma once

template<class F> vector<ll> mongeDP(int n, F w) {
	vector<ll> dp(n+1, LLONG_MAX); vi opt(n+1); dp[0] = 0;
	auto upd = [&](int i, int k) {
		if (ll v = dp[k] + w(k, i); v < dp[i]) dp[i] = v, opt[i] = k; };
	auto rec = [&](auto& f, int l, int r) -> void {
		if (r - l < 2) return;
		int m = (l + r) / 2;
		rep(k, opt[l], opt[r]+1) upd(m, k);
		f(f, l, m); rep(k, l+1, m+1) upd(r, k); f(f, m, r);
	};
	if (n) upd(n, 0), rec(rec, 0, n);
	return dp;
}
