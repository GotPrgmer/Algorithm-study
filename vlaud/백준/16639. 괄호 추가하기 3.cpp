#include <iostream>
#include <climits>

using namespace std;
#define endl '\n'
#define SIZE 20
int n;
char s[SIZE];

// 연쇄 행렬 곱 알고리즘과 유사하다.

// 각 구간별 최대값과 최소값을 모두 구해야 한다. [i][j]는 문자열 i~j까지의 연산 결과다.
int minn[SIZE][SIZE], maxx[SIZE][SIZE];

// 연산자에 따라 값을 반환
int calc(int& a, char& c, int& b)
{
	if (c == '+') return a + b;
	if (c == '-') return a - b;

	return a * b;
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(NULL); cout.tie(NULL);

	cin >> n >> s;

	// 배열 초기화, 최대치 배열을 최소값 INF, 최소치 배열은 최대값 INF로 초기화
	for (int i = 0; i < SIZE; i++)
	{
		for (int j = 0; j < SIZE; j++)
		{
			minn[i][j] = INT_MAX;
			maxx[i][j] = INT_MIN;
		}
	}

	// 각 i번 인덱스의 최대, 최소값을 갱신한다. 가운데는 연산자이므로 2칸 씩 뛴다.
	for (int i = 0; i < n; i += 2)
	{
		minn[i][i] = maxx[i][i] = s[i] - '0';
	}

	// 행렬 연쇄곱과 유사한 방식
	// 길이 3부터 시작하여 n을 초과할 때까지 반복
	for (int len = 3; len <= n; len += 2)
	{
		// 끝 인덱스는 길이 -1부터 n-1까지
		for (int e = len - 1; e < n; e += 2)
		{
			int st = e - len + 1; // 시작 인덱스는 끝 인덱스 - 길이 + 1

			// 시작~끝까지 배열 최대,최소 갱신
			for (int k = st; k < e; k += 2)
			{
				int cand[4] =
				{
					calc(minn[st][k], s[k + 1], minn[k + 2][e]),
					calc(maxx[st][k], s[k + 1], maxx[k + 2][e]),
					calc(minn[st][k], s[k + 1], maxx[k + 2][e]),
					calc(maxx[st][k], s[k + 1], minn[k + 2][e]),
				};


				for (int& num : cand)
				{
					minn[st][e] = min(num, minn[st][e]);
					maxx[st][e] = max(num, maxx[st][e]);
				}
			}
		}
	}

	cout << maxx[0][n - 1];
	return 0;
}