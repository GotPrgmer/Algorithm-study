#include <iostream>
#include <queue>
#include <tuple>
#include <vector>
#include <cmath>

using namespace std;

#define endl '\n'

using int2 = tuple<int, int>;

int getsq(int2& u, int2& v)
{
	auto& [ux, uy] = u;
	auto& [vx, vy] = v;
	int x = abs(ux - vx);
	int y = abs(uy - vy);
	return x * x + y * y;
}

int mst(vector<int2>& edges, int s, int& c)
{
	const int n = edges.size();
	priority_queue<int2, vector<int2>, greater<int2>> q;

	q.emplace(0, s);
	vector<char> visited(n);
	int cnt = n, res = 0;

	while (!q.empty())
	{
		auto [d, idx] = q.top();
		q.pop();

		if (visited[idx]) continue;
		visited[idx] = 1;
		res += d;
		if (--cnt == 0) return res;

		for (int i = 0; i < n; i++)
		{
			if (visited[i]) continue;
			int dist = getsq(edges[idx], edges[i]);
			if (dist < c) continue;
			q.emplace(dist, i);
		}
	}

	return cnt ? -1 : res;
}

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	vector<int2> edges;
	int n, c;
	cin >> n >> c;

	for (int i = 0; i < n; i++)
	{
		int x, y;
		cin >> x >> y;
		edges.emplace_back(x, y);
	}

	cout << mst(edges, 0, c);

	return 0;
}