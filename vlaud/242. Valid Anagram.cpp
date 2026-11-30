#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    bool isAnagram(string s, string t) {
		// 길이가 다르면 false 반환
        if (s.size() != t.size()) return false;
		// 알파벳 개수 저장 배열
        int mp[26] = {};

		// s 문자열의 알파벳 개수 저장
        for (char& c : s) ++mp[c - 'a'];

		// t 문자열의 알파벳 개수와 비교
        for (char& c : t)
        {
			// 알파벳 개수가 0보다 작으면 false 반환
            if (--mp[c - 'a'] == -1) return false;
        }

        return true;
    }
};