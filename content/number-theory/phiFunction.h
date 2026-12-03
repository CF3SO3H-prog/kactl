/**
 * Author: Håkan Terelius
 * Date: 2009-09-25
 * License: CC0
 * Source: http://en.wikipedia.org/wiki/Euler's_totient_function
 * Description: \emph{Euler's $\phi$} function is defined as $\phi(n):=\#$ of positive integers $\leq n$ that are coprime with $n$.
 * $\phi(1)=1$, $p$ prime $\Rightarrow \phi(p^k)=(p-1)p^{k-1}$, $m,n$ coprime $\Rightarrow \phi(mn)=\phi(m)\phi(n)$.
 * If $n=p_1^{k_1}p_2^{k_2} ... p_r^{k_r}$ then $\phi(n) = (p_1-1)p_1^{k_1-1}...(p_r-1)p_r^{k_r-1}$.
 * $\phi(n)=n \cdot \prod_{p|n}(1-1/p)$.
 *
 * $\sum_{d|n} \phi(d) = n$, $\sum_{1\leq k \leq n, \gcd(k,n)=1} k = n \phi(n)/2, n>1$
 *
 * \textbf{Euler's thm}: $a,n$ coprime $\Rightarrow a^{\phi(n)} \equiv 1 \pmod{n}$.
 *
 * \textbf{Fermat's little thm}: $p$ prime $\Rightarrow a^{p-1} \equiv 1 \pmod{p}$ $\forall a$.
 *
 * Linear (Euler) sieve below gives lp (least prime factor), $\phi$, $\mu$ in $O(N)$.
 * Other multiplicative $f$: also store $e$ = lp-power of $i$; then
 * $f(ip) = f(i/e)f(ep)$ if $p = $ lp$[i]$, else $f(i)f(p)$.
 * Status: stress-tested
 */
#pragma once

const int LIM = 5000000;
int lp[LIM], phi[LIM], mu[LIM]; vi pr;
void sieve() {
	phi[1] = mu[1] = 1;
	rep(i,2,LIM) {
		if (!lp[i]) lp[i] = i, pr.push_back(i), phi[i] = i - 1, mu[i] = -1;
		for (int p : pr) {
			if (p > lp[i] || p > (LIM - 1) / i) break;
			lp[i * p] = p;
			phi[i * p] = phi[i] * (p == lp[i] ? p : p - 1);
			mu[i * p] = p == lp[i] ? 0 : -mu[i];
		}
	}
}
