/**
 * Author: Simon Lindholm, adamant
 * Date: 2016-03-22
 * License: CC0
 * Source: hacKIT, NWERC 2015; https://codeforces.com/blog/entry/111602
 * Description: Sets that find the k'th smallest element (0-indexed
 * find\_by\_order) and count the elements $< x$ (order\_of\_key).
 * The pb\_ds Tree takes any key but is a set. For a multiset store
 * pair(x, unique id); never use less\_equal (breaks erase/find). For a
 * map, change \texttt{null\_type}. The OrderedSet is a multiset of ints
 * in $[0, N)$, much faster; declare it globally. As a set: insert only
 * if !count(x).
 * Time: O(\log N)
 * Status: stress-tested
 */
#pragma once

#include <bits/extc++.h> /** keep-include */
using namespace __gnu_pbds;
template<class T>
using Tree = tree<T, null_type, less<T>, rb_tree_tag,
    tree_order_statistics_node_update>;
void example() {
	Tree<int> t, t2; t.insert(8);
	auto it = t.insert(10).first;
	assert(it == t.lower_bound(9));
	assert(t.order_of_key(10) == 1);
	assert(t.order_of_key(11) == 2);
	assert(*t.find_by_order(0) == 8);
	t.join(t2); // assuming T < T2 or T > T2, merge t2 into t
	Tree<pii> ms; int id = 0; // multiset
	ms.insert({5, id++}); ms.insert({5, id++});
	ms.erase(ms.lower_bound({5, INT_MIN})); // erase one 5
	assert(ms.order_of_key({6, INT_MIN}) == 1); // # elements < 6
}

template<int N> struct OrderedSet {
	int s[N + 1] = {}, cnt[N] = {}, num = 0;
	void upd(int x, int v) { for (++x; x <= N; x += x&-x) s[x] += v; }
	void insert(int x) { cnt[x]++, num++, upd(x, 1); }
	void erase(int x) { if (cnt[x]) cnt[x]--, num--, upd(x, -1); } // one
	int size() const { return num; }
	int count(int x) const { return cnt[x]; }
	int order_of_key(int x) const { // number of elements < x
		int r = 0; for (; x; x -= x&-x) r += s[x]; return r;
	}
	int find_by_order(int k) const { // kth smallest, -1 if k >= size()
		if (k >= num) return -1;
		int x = 0;
		for (int i = 1 << __lg(N); i; i /= 2)
			if (x + i <= N && s[x + i] <= k) k -= s[x + i], x += i;
		return x;
	}
	int next(int x) const { // smallest element >= x, -1 if none
		return find_by_order(order_of_key(x));
	}
	int prev(int x) const { // largest element <= x, -1 if none
		int k = order_of_key(x + 1);
		return k ? find_by_order(k - 1) : -1;
	}
};
