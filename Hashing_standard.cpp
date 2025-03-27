//template taken from YouKnowWho and RakibJoy

#include<bits/stdc++.h>
#define ll long long
#define F  first
#define S  second
using namespace std;


const int N = 200005;
const int MOD1 = 127657753, MOD2 = 987654319;
const int b1 = 137, b2 = 277;
int inv1, inv2;

ll BigMod(ll a, ll b, int m) {
	if (b == 0)return 1 % m;
	else if (b % 2 == 0) {
		ll temp = BigMod(a, b / 2, m);
		return ((temp % m) * (temp % m)) % m;
	} else {
		return ((a % m) * BigMod(a, b - 1, m) % m) % m;
	}
}

pair<ll, ll> pw[N], inpw[N];

void Precal()
{
	pw[0] = {1, 1};
	inpw[0] = {1, 1};
	inv1 = BigMod(b1, MOD1 - 2, MOD1);
	inv2 = BigMod(b2, MOD2 - 2, MOD2);

	for (int i = 1; i < N; i++)
	{
		pw[i].F = 1LL * pw[i - 1].F * b1 % MOD1;
		pw[i].S = 1LL * pw[i - 1].S * b2 % MOD2;
		inpw[i].F = 1LL * inpw[i - 1].F * inv1 % MOD1;
		inpw[i].S = 1LL * inpw[i - 1].S * inv2 % MOD2;
	}
}

struct Hashing
{
	int sz;
	string s;
	std::vector<pair<int, int>> h_tab;
	Hashing() {}
	Hashing(string ss)
	{
		s = ss;
		sz = (int)s.size();
		h_tab.push_back({0, 0});
		for (int i = 0; i < sz; i++) {
			pair<ll, ll> p;
			p.F = (h_tab[i].F + 1LL * pw[i].F * s[i] % MOD1) % MOD1;
			p.S = (h_tab[i].S + 1LL * pw[i].S * s[i] % MOD2) % MOD2;
			h_tab.push_back(p);
		}
	}
	pair<int, int> get_hash_value(int l, int r) { //1 - indexed
		assert(1 <= l && l <= r && r <= sz);
		pair<ll, ll> ans;
		ans.F = (h_tab[r].F - h_tab[l - 1].F + MOD1) * 1LL * inpw[l - 1].F % MOD1;
		ans.S = (h_tab[r].S - h_tab[l - 1].S + MOD2) * 1LL * inpw[l - 1].S % MOD2;
		return ans;
	}
	pair<int, int> get_hash_value() //1 - indexed
	{
		return get_hash_value(1, sz);
	}
};
pair<int, int> merge(pair<int, int> x, pair<int, int> y, int z) //z - len of x
{
	pair<int, int> ans;
	ans.F = (x.F + (1LL * pw[z].F * y.F) % MOD1) % MOD1;
	ans.S = (x.S + (1LL * pw[z].S * y.S) % MOD1) % MOD1;
	return ans;
}

int main()
{
	;
}