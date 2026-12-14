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

int n, q; // 노드 개수, 문자 개수

// 유니온 파인드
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

	cin >> n >> q; // 노드와 쿼리 개수 입력

	vector<int3> links, query; // 간선, 쿼리 배열

	for (int i = 0; i < n - 1; i++)
	{
		int u, v, r; // u,v: 연결된 두 노드, r: usado
		cin >> u >> v >> r;
		links.emplace_back(r, u, v); // usado가 앞에 가게 삽입
	}

	for (int i = 0; i < q; i++)
	{
		int k, v; // 요구 usado와 시작 노드
		cin >> k >> v;
		query.emplace_back(k, v, i); // k, v, 쿼리 순서 인덱스 삽입
	}

	sort(begin(links), end(links), greater<int3>()); // 가장 큰 usado 기준으로 내림차순 정렬
	sort(begin(query), end(query), greater<int3>()); // 가장 큰 요구 usado 기준 내림차순 정렬
	DSU ds(n);

	vector<int> res(q); // 답 배열
	int idx = 0;

	// [요구 usado, 시작 노드, 질문 인덱스]
	for (const auto& [k, qv, i] : query)
	{
		while (idx < links.size() && get<0>(links[idx]) >= k) // 요구 usado 값 이상인 간선들 전부 집합 연결
		{
			const auto& [r, lu, lv] = links[idx]; // [usado, u, v] = 현재 인덱스
			ds.merge(lu, lv); // 집합 연결
			idx++;
		}
		res[i] = ds.getsize(qv) - 1; // res[질문 인덱스] = 시작노드의 집합 크기 -1 할당
	}

	for (int i = 0; i < q; i++)
	{
		cout << res[i] << endl; // 답 순서대로 출력
	}
	return 0;
}