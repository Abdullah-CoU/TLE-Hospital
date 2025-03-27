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
#define sz                  200005
using namespace std;

ll BigMod(ll a, ll b, ll mod) {
	if (b == 0)return 1 % mod;
	else if (b % 2 == 0) {
		ll temp = BigMod(a, b / 2, mod);
		return ((temp % mod) * (temp % mod)) % mod;
	} else {
		return ((a % mod) * BigMod(a, b - 1, mod) % mod) % mod;
	}
}
ll n, a[sz];

void Solve(int t)
{
	ll i, j, ans = 0, fg = 0;
	cin >> n;
	for (i = 1; i <= n; i++)
	{
		cin >> a[i];
	}

	ll small  = 119;
	ll big = 1e9 + 7;
	ll mod = 1e9 + 9;

	std::vector<ll> hash(n + 1);
	for (i = 1; i <= n; i++)
	{
		hash[i] = BigMod((a[i] + small), big, mod);
		hash[i] = (hash[i - 1] + hash[i]) % mod;
	}

	int q;
	cin >> q;
	while (q--)
	{
		int l, r;
		cin >> l >> r;
		ll val = hash[r] - hash[l - 1];
		val %= mod;
		if (val < 0)
			val += mod;

		int l2, r2;
		cin >> l2 >> r2;
		ll val2 = (hash[r2] - hash[l2 - 1] + mod) % mod;

		if (val == val2) {
			cout << "Identical set\n";
		}
	}
}

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t, T = 1;
	// cin >> T;
	for (t = 1; t <= T; t++)
		Solve(t);
	return 0;
}
