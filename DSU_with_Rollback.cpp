/**
 *
**/
#include<bits/stdc++.h>
#define ll          long long
#define nl          '\n'
#define F           first
#define S           second
#define pb          push_back
#define all(a)      (a.begin()),(a.end())
#define Input       freopen("in.txt","r",stdin)
#define Output      freopen("out.txt","w",stdout)
#define PI          2*acos(0.0)
#define int128      __int128
#define gcd         __gcd
#define pii         pair<int,int>
#define MOD         1000000007
#define dbg(x)      cerr << #x << " = " << x << '\n'
#define UNIQUE(X)   (X).erase(unique(all(X)),(X).end())
using namespace std;
#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
template<typename T> using orderset = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;



const int N = 5e5 + 5;


struct Rollback_DSU
{
	vector<int>par, sz;
	vector<pair<int, int>>history;
	int comp;

	Rollback_DSU() {}
	Rollback_DSU(int n) : par(n + 1), sz(n + 1, 1) {
		iota(par.begin(), par.end(), 0);
		comp = n;
	}
	int find(int u) {
		while (u != par[u])
			u = par[u];
		return u;// critical path compression is not allowed
	}
	bool merge(int u, int v)
	{
		u = find(u);
		v = find(v);

		if (u != v)
		{
			if (sz[u] < sz[v])
				swap(u, v);
			history.push_back({u, v});
			par[v] = u;
			sz[u] += sz[v];
			comp--;
			return true;
		}
		else
		{
			history.push_back({ -1, -1});
			return false;
		}
	}
	int snapshot() {
		return history.size();
	}
	void Rollback(int t)
	{
		while (history.size() > t) {
			auto [u, v] = history.back();
			history.pop_back();
			if (u == -1)
				continue;
			comp++;
			par[v] = v;
			sz[u] -= sz[v];
		}
	}
	int Size(int u)
	{
		return sz[find(u)];
	}
};

Rollback_DSU dsu;

int n;
vector<pii> g[N];

ll ans = 0;

void calc(int l, int r)
{
	if (l == r)
	{
		for (auto [u, v] : g[l]) {
			ans += 1LL * dsu.Size(u) * dsu.Size(v);
		}
		return;
	}

	int mid = (l + r) >> 1;

	int snap = dsu.snapshot();

	for (int i = l; i <= mid; i++) {
		for (auto [u, v] : g[i]) {
			dsu.merge(u, v);
		}
	}

	calc(mid + 1, r);

	dsu.Rollback(snap);

	for (int i = mid + 1; i <= r; i++) {
		for (auto [u, v] : g[i]) {
			dsu.merge(u, v);
		}
	}

	calc(l, mid);

	dsu.Rollback(snap);

	return ;
}
void Solve()
{
	cin >> n;
	dsu = Rollback_DSU(n);
	for (int i = 1; i < n; i++) {
		int u, v, w;
		cin >> u >> v >> w;
		g[w].push_back({u, v});
	}

	calc(1, n);

	cout << ans << nl;
}

int32_t main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t, T = 1;
	// cin >> T;
	for (t = 1; t <= T; t++)
		Solve();
	return 0;
}

