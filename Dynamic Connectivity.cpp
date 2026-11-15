/**
 * https://cses.fi/problemset/task/2133/
 * CSES - Dynamic Connectivity
 * 2 types of operation
 * 1. Add an edge
 * 2. remove an edge
 * Problem: report the number of components after every event
 * Solve using dynamic connectivity
 * Segment tree for a range where one edge is active
 * then dfs on the segment tree
**/
#include<bits/stdc++.h>
#define ll          long long
#define nl          '\n'
#define F           first
#define S           second
#define pb          push_back
#define all(a)      (a.begin()),(a.end())
#define Input       freopen("connect.in","r",stdin)
#define Output      freopen("connect.out","w",stdout)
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



const int N = 4e5 + 5;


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

int n, m, k, ans[N];
vector<pii> tr[N];

void update(int node, int b, int e, int l, int r, int u, int v)
{
	if (l > e or r < b) return ;
	if (b >= l and e <= r)
	{
		tr[node].push_back({u, v});
		return ;
	}
	int mid = (b + e) >> 1;
	update(node * 2, b, mid, l, r, u, v);
	update(node * 2 + 1, mid + 1, e, l, r, u, v);
}

void dfs(int node, int b, int e)
{
	int snap = dsu.snapshot();
	for (auto [u, v] : tr[node]) {
		dsu.merge(u, v);
	}

	if (b == e)
	{
		ans[b] = dsu.comp;
	}
	else {
		int mid = (b + e) >> 1;
		dfs(node * 2, b, mid);
		dfs(node * 2 + 1, mid + 1, e);
	}
	dsu.Rollback(snap);
}
void Solve()
{
	cin >> n >> m >> k;
	dsu = Rollback_DSU(n);

	map<pii, int> mp;

	for (int i = 1; i <= m; i++) {
		int u, v; cin >> u >> v;
		if (u > v) swap(u, v);
		mp[ {u, v}] = 0;
	}

	for (int i = 1; i <= k; i++)
	{
		int type; cin >> type;

		if (type == 1)
		{
			int u, v;
			cin >> u >> v;
			if (u > v) swap(u, v);
			mp[ {u, v}] = i;
		}
		else {
			int u, v; cin >> u >> v;
			if (u > v) swap(u, v);

			// update range
			int l = mp[ {u, v}];
			int r = i - 1;
			update(1, 0, k + 1, l, r, u, v);
			mp.erase({u, v});
		}
	}

	for (auto it : mp) {
		auto [u, v] = it.F;
		int l = it.S;
		int r = k ;
		update(1, 0, k + 1, l, r, u, v);
	}
	dfs(1, 0, k + 1);
	for (int i = 0; i <= k; i++)
		cout << ans[i] << " \n"[i == k];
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

