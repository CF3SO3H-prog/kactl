#include "../utilities/template.h"
#include "../../content/various/MongeDP.h"

int main() {
	srand(7);
	rep(it,0,20000) {
		int n = rand() % 12 + (it % 50 == 0 ? 60 : 0);
		int R = rand() % 3 == 0 ? 2 : 30; // small range => many ties
		// Random Monge: w(k,i) = u[k] + v[i] + sum_{x<=k, y>=i} c[x][y], c >= 0
		vector<vector<ll>> c(n+1, vector<ll>(n+1)), S(n+2, vector<ll>(n+2));
		rep(x,0,n+1) rep(y,0,n+1) c[x][y] = rand() % 3 ? 0 : rand() % R;
		for (int x = 0; x <= n; x++) for (int y = n; y >= 0; y--)
			S[x+1][y] = c[x][y] + S[x][y] + S[x+1][y+1] - S[x][y+1];
		vector<ll> u(n+1), v(n+1);
		rep(i,0,n+1) u[i] = rand() % 50 - 25, v[i] = rand() % 50 - 25;
		vector<ll> pre(n+1);
		rep(i,0,n) pre[i+1] = pre[i] + rand() % 10;
		int type = rand() % 2;
		auto w = [&](int k, int i) -> ll {
			assert(0 <= k && k < i && i <= n);
			if (type) return (pre[i]-pre[k])*(pre[i]-pre[k]) + 7;
			return u[k] + v[i] + S[k+1][i];
		};
		vector<ll> dp(n+1, LLONG_MAX); dp[0] = 0;
		rep(i,1,n+1) rep(k,0,i) dp[i] = min(dp[i], dp[k] + w(k, i));
		assert(mongeDP(n, w) == dp);
	}
	// call count on a big instance
	int n = 1 << 17; ll calls = 0;
	vector<ll> pre(n+1);
	rep(i,0,n) pre[i+1] = pre[i] + rand() % 1000;
	mongeDP(n, [&](int k, int i) {
		calls++; return (pre[i]-pre[k])*(pre[i]-pre[k]) / 1000 + 100000;
	});
	assert(calls <= 4LL * n * 17);
	cout<<"Tests passed!"<<endl;
}
