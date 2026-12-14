#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

class Solution {
public:
    string minWindow(string s, string t) {
        int mp[256] = {};

        // t의 문자 개수를 센다
        for (char& c : t) ++mp[c];

        const int n = s.size();

        // 최소길이, 현재 왼쪽 포인터, 길이 최소가 되는 왼쪽 포인터, t의 각 문자 사용 개수
        int len = INT_MAX, l = 0, p = 0, amount = 0;

        for (int i = 0; i < n; i++)
        {
            // i의 문자가 t에 존재하면 amount 증가
            if (mp[s[i]]-- > 0) amount++;

            // t의 문자를 다 채웠을 시
            while (amount == t.size())
            {
                // 최소 길이와 왼쪽 포인터 갱신
                if (len > i - l + 1)
                {
                    len = i - l + 1; // 최소길이 갱신
                    p = l; // 최소 포인터 갱신
                }

                if (++mp[s[l++]] > 0) amount--; // 왼쪽 포인터의 문자 다시 회복
            }
        }

        return len == INT_MAX ? "" : s.substr(p, len); // 최소 길이가 갱신되었으면 문자 부분배열 반환
    }
};