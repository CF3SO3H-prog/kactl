/**
 * Author: unknown
 * Description: Flow with lower bounds $d(e) \le f(e) \le c(e)$. Give each edge
 * capacity $c(e) - d(e)$. For each vertex $v$ let $D(v) = \sum_u d(u, v) - \sum_w d(v, w)$
 * (lower bounds in minus out); add $s' \to v$ with capacity $D(v)$ if $D(v) > 0$,
 * else $v \to t'$ with capacity $-D(v)$. Add $t \to s$ with capacity $\infty$
 * (omit for a circulation). Feasible iff maxflow($s'$, $t'$) saturates all edges out
 * of $s'$; then $f(e) = f'(e) + d(e)$, and the $s$-$t$ flow value is $f'(t, s)$.
 * For max flow, then delete $t \to s$ and add maxflow($s$, $t$) in the residual graph;
 * for min flow, delete $t \to s$ and subtract maxflow($t$, $s$).
 * Node supply $b(v)$ (negative for demand) is just added to $D(v)$.
 * Time: dependent on flow algorithm
 */
