// 1번쨰 풀이 dfs

//#include <iostream>
//#include <algorithm>
//#include <vector>
//#include <climits>
//#include <tuple>
//
//using namespace std;
//#define endl '\n'
//using int2 = tuple<int, int>;
//
//vector<vector<int2>> grp(5001);
//bool visited[5000];
//int n, q;
//
//int dfs(int idx, int& usado, int cur)
//{
//	visited[idx] = true;
//	int cnt = 0;
//
//	for (auto& [i, u] : grp[idx])
//	{
//		if (visited[i]) continue;
//		int minn = min(cur, u);
//		if (minn < usado) continue;
//		cnt++;
//		cnt += dfs(i, usado, minn);
//	}
//	return cnt;
//}
//
//int main()
//{
//	ios::sync_with_stdio(0);
//	cin.tie(0); cout.tie(0);
//
//	cin >> n >> q;
//
//	for (int i = 0; i < n - 1; i++)
//	{
//		int a, b, usado;
//
//		cin >> a >> b >> usado;
//		grp[a].emplace_back(b, usado);
//		grp[b].emplace_back(a, usado);
//	}
//
//	while (q--)
//	{
//		int usado, num;
//		cin >> usado >> num;
//		cout << dfs(num, usado, INT_MAX) << endl;
//		fill(visited, visited + n + 1, false);
//	}
//	return 0;
//}

// 2번째 풀이 union-find
#include <iostream>
#include <algorithm>
#include <vector>
#include <tuple>
#include <numeric>

using namespace std;
#define endl '\n'
using int3 = tuple<int, int, int>;

int n, q;

class DSU
{
public:
	DSU(int n)
	{
		par.resize(n + 1);
		iota(begin(par), end(par), 0);
		size.resize(n + 1, 1);
	}

	int find(int x)
	{
		while (x != par[x])
		{
			par[x] = par[par[x]];
			x = par[x];
		}
		return x;
	}

	void merge(int a, int b)
	{
		a = find(a); b = find(b);

		if (a == b) return;

		if (size[a] < size[b]) swap(a, b);

		par[b] = a;

		size[a] += size[b];
	}

	int getsize(int x)
	{
		x = find(x);
		return size[x];
	}
private:
	vector<int> par, size;
};
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);

	cin >> n >> q;

	vector<int3> links, query;

	for (int i = 0; i < n - 1; i++)
	{
		int u, v, r;
		cin >> u >> v >> r;
		links.emplace_back(r, u, v);
	}

	for (int i = 0; i < q; i++)
	{
		int k, v;
		cin >> k >> v;
		query.emplace_back(k, v, i);
	}

	sort(begin(links), end(links), greater<int3>());
	sort(begin(query), end(query), greater<int3>());
	DSU ds(n);

	vector<int> res(q);
	int idx = 0;

	for (const auto& [k, qv, i] : query)
	{
		while (idx < links.size() && get<0>(links[idx]) >= k)
		{
			const auto& [r, lu, lv] = links[idx];
			ds.merge(lu, lv);
			idx++;
		}
		res[i] = ds.getsize(qv) - 1;
	}

	for (int i = 0; i < q; i++)
	{
		cout << res[i] << endl;
	}
	return 0;
}