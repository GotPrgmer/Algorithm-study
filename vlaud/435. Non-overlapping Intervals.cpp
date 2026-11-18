#include <iostream>
#include <vector>
#include <algorithm>
#include <pair>

using namespace std;

class Solution {
    using ipair = pair<int, int>;
public:
    int eraseOverlapIntervals(vector<vector<int>>& intervals) {
        const int n = intervals.size();
        vector<ipair> jobs;

        for (auto& e : intervals)
        {
            jobs.emplace_back(e[1], e[0]);
        }

        // 마지막 숫자 기준으로 정렬
        sort(begin(jobs), end(jobs));

        // dp[i] = 1-인덱스 기반 i번째 원소 (0-인덱스 기반 i-1번째)까지의 최대 겹치지 않는 원소 횟수
        vector<int> dp(n + 1); // dp[0] = 0
        for (int i = 0; i < n; i++)
        {
            auto& [e, s] = jobs[i];
            int idx = upper(jobs, s, 0, i); // 현재 원소의 시작을 넘는 최초의 끝을 가진 원소의 인덱스 탐색

            // idx는 0-인덱스 기반 현재 원소의 시작을 넘는 원소의 자리이자, 1-인덱스 기반 현재 원소의 시작을 넘지 못하는 최초의 원소 자리
            dp[i + 1] = max(dp[i], dp[idx] + 1);
        }

        return n - dp[n];
    }

    // upper bound 이진 탐색 
    int upper(vector<ipair>& jobs, int& target, int l, int r)
    {
        while (l < r)
        {
            int m = l + (r - l) / 2;
            
            if (jobs[m].first <= target) l = m + 1; // 만약 m 인덱스 자리의 first(intervals의 끝자리)가 target 이하면 그 다음부터 탐색
            else r = m; // 만약 넘는다면 오른쪽 포인터를 m 자리로 옮김
        }

        return l;
    }
};