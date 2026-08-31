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
#define MOD         1000000007
using namespace std;


const int N = 1e4 + 2;
int n, w[2 * N], h[2 * N];
int dp[2 * N];

struct segtree
{
#define lft (node<<1)
#define rgt ((node<<1)|1)

	std::vector<ll> tree;
	segtree() {}
	segtree(int n) {
		tree.assign(4 * n, 0);
	}

	inline ll merge(int a, int b) {
		return max(a, b);
	}

	void Build(int node, int b, int e) {
		if (b == e) {
			tree[node] = 0;
			return ;
		}
		int mid = (b + e) >> 1;
		Build(lft, b, mid);
		Build(rgt, mid + 1, e);
		tree[node] = merge(tree[lft], tree[rgt]);
	}

	void Update(int node, int b, int e, int i, ll val) {
		if (i < b || i > e) return ;
		if (b == e && b == i) {
			tree[node] = val;
			return ;
		}
		int mid = (b + e) >> 1;
		Update(lft, b, mid, i, val);
		Update(rgt, mid + 1, e, i, val);
		tree[node] = merge(tree[lft], tree[rgt]);
	}

	ll Query(int node, int b, int e, int i, int j) {
		if (j < b || i > e) return 0;
		if (b >= i && e <= j) {
			return tree[node];
		}
		int mid = (b + e) >> 1;
		return merge(Query(lft, b, mid, i, j), Query(rgt, mid + 1, e, i, j));
	}

};
void Solve()
{
	cin >> n;
	int mxw = 0, mxh = 0;
	std::vector<pair<int, int>> v;
	for (int i = 1; i <= n; i++) {
		cin >> w[i] >> h[i];
		v.push_back({w[i], -h[i]});
	}
	sort(all(v));
	int m = 1e4;
	segtree st(m);
	st.Build(1, 1, m);
	int ans = 0;
	for (int i = 0; i < n; i++) {
		dp[i] = 1 + st.Query(1, 1, m, -v[i].S, m);
		ans = max(ans, dp[i]);
		st.Update(1, 1, m, -v[i].S, dp[i]);
	}

	cout << ans << nl;
}

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t, T = 1;
	cin >> T;
	for (t = 1; t <= T; t++)
		Solve();
	return 0;
}
