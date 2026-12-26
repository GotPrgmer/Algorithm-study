#include <iostream>
#include <vector>
#include <tuple>
#include <deque>
#include <climits>

using namespace std;

using int2 = tuple<int, int>;
#define endl '\n'

/*
* 이진 탐색으로 목표 최소 가격 탐색한다.
* 0-1 bfs로 탐색 가격이 공짜 파이프를 얼마나 사용하는 지 계산 후, 주어진 k보다 더 적거나 많이 사용하면 목표치를 중간으로 갱신한다.
*/

// n: 노드 수, p: 간선 수, k: 공짜 간선 수
int n, p, k, maxx;
// 0-1 bfs: 데크를 이용, 가중치가 0이면 앞에, 1이면 뒤에 삽입한다.
// target: 목표 최소값
bool bfs(vector<vector<int2>>& grp, int& target)
{
	vector<int> dists(n + 1, INT_MAX); // 가격을 INF로 초기화
	deque<int2> d; // 데크
	dists[1] = 0; // 시작점은 0으로 설정
	d.emplace_back(1, 0); // 데크에 (노드, 가격) 삽입

	while (!d.empty())
	{
		auto [cur, dist] = d.front(); // 데크 왼쪽의 (노드, 가격) 꺼낸다.
		d.pop_front();

		if (dists[cur] < dist) continue; // 갱신된 가격보다 크면 스킵

		// 현재 노드에 연결된 모든 (다음 노드, 가격)
		for (auto& [nxt, pr] : grp[cur])
		{
			// 가격이 target보다 크면 공짜 파이프를 써야하므로 1 상승, 아니면 공짜 파이프를 사용하지 않으므로 0
			int g = target < pr ? dists[cur] + 1 : dists[cur];
			if (dists[nxt] <= g) continue; // 갱신된 가격보다 크면 스킵

			if (target < pr) d.emplace_back(nxt, g); // 목표 가격보다 크면 뒤에 삽입
			else d.emplace_front(nxt, g); // 목표 가격 이하면 앞에 삽입

			dists[nxt] = g; // 가격 갱신
		}
	}

	return k >= dists[n]; // 사용 공짜 파이프가 주어진 공짜 파이프 이하라면 true 반환
}

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);

	cin >> n >> p >> k;

	// 간선 연결
	vector<vector<int2>> grp(n + 1);
	for (int i = 0; i < p; i++)
	{
		int u, v, pr;

		cin >> u >> v >> pr;
		maxx = max(pr, maxx); // 최대 가격 갱신
		grp[u].emplace_back(v, pr);
		grp[v].emplace_back(u, pr);
	}

	// 예상되는 가능 범위 설정. 불가능한 범위는 범위에서 제외
	int l = 0, r = maxx;

	while (l < r)
	{
		int m = l + (r - l) / 2;

		if (bfs(grp, m)) r = m; // m이 가능한 가격이면 r을 m의 위치로 옮김
		else l = m + 1; // 불가능한 가격이면 l을 m의 오른쪽 칸으로 옮김
	}
	
	cout << (bfs(grp, maxx) ? r : -1); // 최대값이 불가능하다면 -1, 아니면 r 반환
	return 0;
}