#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        const int n = s.size();
		bool mp[128] = { false }; // ASCII 문자 개수만큼의 배열 생성
		if (n < 2) return n; // 문자열 길이가 1 이하이면 그대로 반환
		int l = 0, length = 0; // l: 현재 확인 중인 문자열의 시작 인덱스, length: 최대 길이
        for (int i = 0; i < n; i++) {
			while (mp[s[i]]) mp[s[l++]] = false; // 중복된 문자가 나오면 l을 증가시키면서 중복 제거

			mp[s[i]] = true; // 현재 문자를 방문 처리

			length = max(length, i - l + 1); // 최대 길이 갱신
        }

        return length;
    }
};