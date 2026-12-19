#include <iostream>
#include <algorithm>
#include <string>

using namespace std;

// 슬라이딩 윈도우 기겁
class Solution {
public:
    vector<int> findAnagrams(string s, string p) {
        const int n = s.size();
        int mp[26] = {};
        for (char& c : p) ++mp[c - 'a']; // p의 문자 개수 세기
        vector<int> res;
        int l = 0, cnt = 0;
        for (int i = 0; i < n; i++)
        {
            if (mp[s[i] - 'a']-- > 0) cnt++; // p에 존재하는 문자면 cnt 상승

            // p에 더이상 없는 문자면 왼쪽 포인터 이동하면서 개수 복원
            while (mp[s[i] - 'a'] < 0)
            {
                if (++mp[s[l++] - 'a'] > 0) cnt--; // p에 있는 문자열을 복원하는 중이면 cnt 감소
            }

            if (cnt == p.size()) res.emplace_back(l); // cnt가 p의 길이와 같으면 왼쪽 포인터 위치 삽입
        }

        return res;
    }
};