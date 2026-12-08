#include "../utilities/template.h"
#include "../../content/data-structures/OrderStatisticTree.h"

const int N = 37;
OrderedSet<N> os;

int main() {
	example();
	srand(17);
	rep(it,0,300) {
		os = OrderedSet<N>();
		multiset<int> ref;
		Tree<pii> ms; int id = 0;
		rep(q,0,400) {
			int x = rand() % N;
			if (rand() % 3) os.insert(x), ref.insert(x), ms.insert({x, id++});
			else {
				os.erase(x);
				if (ref.count(x)) ref.erase(ref.find(x));
				auto e = ms.lower_bound({x, INT_MIN});
				if (e != ms.end() && e->first == x) ms.erase(e);
			}
			assert(os.size() == sz(ref) && sz(ms) == sz(ref));
			assert(os.count(x) == (int)ref.count(x));
			vi v(all(ref));
			rep(k,0,N) {
				int lb = (int)(lower_bound(all(v), k) - v.begin());
				assert(os.order_of_key(k) == lb);
				assert((int)ms.order_of_key({k, INT_MIN}) == lb);
				int e = k < sz(v) ? v[k] : -1;
				assert(os.find_by_order(k) == e);
				if (k < sz(v)) assert(ms.find_by_order(k)->first == e);
				auto nx = lower_bound(all(v), k);
				assert(os.next(k) == (nx == v.end() ? -1 : *nx));
				auto pv = upper_bound(all(v), k);
				assert(os.prev(k) == (pv == v.begin() ? -1 : *--pv));
			}
		}
	}
	cout<<"Tests passed!"<<endl;
}
