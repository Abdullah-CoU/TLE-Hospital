#include<bits/stdc++.h>
#define sz 100005
using namespace std;

int parent[20][sz], level[sz];
std::vector<int> graph[sz];

void DFS(int u, int par)
{
	parent[0][u] = par;
	for (int i = 1; i <= 19; i++) {
		parent[i][u] = parent[i - 1][parent[i - 1][u]];
	}
	for (auto v : graph[u])
	{
		if (v != par) {
			level[v] = level[u] + 1;
			DFS(v, u);
		}
	}
}
int find_LCA(int x, int y) {
	if (level[x] < level[y]) swap(x, y);
	int diff = level[x] - level[y];
	// lift x up by diff
	for (int b = 0; b < 20; ++b) {
		if ((diff >> b) & 1) x = parent[b][x];
	}
	if (x == y) return x;
	for (int b = 19; b >= 0; --b) {
		int px = parent[b][x];
		int py = parent[b][y];
		if (px != py) {
			x = px;
			y = py;
		}
	}
	return parent[0][x];
}


int main() {
	int n, i, u, v;
	cin >> n;
	for (i = 1; i < n; i++)
	{
		cin >> u >> v;
		graph[u].push_back(v);
		graph[v].push_back(u);
	}

	DFS(1, 1);
	int q;
	cin >> q;
	while (q--)
	{
		cin >> u >> v;
		cout << find_LCA(u , v) << endl;
	}
	return 0;
}
