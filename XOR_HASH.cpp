#include<bits/stdc++.h>
#define ll                  long long
#define endl                '\n'
#define F                   first
#define S                   second
#define all(a)              (a.begin()),(a.end())
#define UNIQUE(X)           (X).erase(unique(all(X)),(X).end())
#define SORT_UNIQUE(c)      (sort(c.begin(),c.end()), c.resize(distance(c.begin(),unique(c.begin(),c.end()))))
#define ms(a,b)             memset(a, b, sizeof(a))
#define Input               freopen("in.txt","r",stdin)
#define Output              freopen("out.txt","w",stdout)
#define MOD                 1000000007
#define sz                  1000005
using namespace std;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
ll my_rand(ll l, ll r)
{
	return uniform_int_distribution<ll>(l , r) (rng);
}

ll n, a[sz], pre[sz], ran[sz];

void Solve(int t)
{
	ll i, j, ans = 0, fg = 0, q;

	cin >> n >> q;

	for (i = 1; i <= n; i++)
	{
		cin >> a[i];
		a[i] = ran[a[i]];
		a[i] ^= a[i - 1];
	}

	while (q--) {
		int l, r;
		cin >> l >> r;
		if ((a[r]^a[l - 1]) == pre[r - l + 1]) {
			cout << "YES\n";
		}
		else
			cout << "NO\n";
	}
}

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	for (int i = 1; i < sz; i++)
	{
		ran[i] = my_rand(1, 1e18);
		pre[i] = pre[i - 1] ^ ran[i];
	}
	int t, T = 1;
	cin >> T;
	for (t = 1; t <= T; t++)
		Solve(t);
	return 0;
}
