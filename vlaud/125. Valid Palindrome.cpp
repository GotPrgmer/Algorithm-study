#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    bool isPalindrome(string s) {
        int l = 0, r = s.size() - 1;

        while (l < r)
        {
            // 숫자나 알파벳이 아닌 경우 건너뛰기
			while (l < r && !isalnum(s[l])) l++; 
            while (l < r && !isalnum(s[r])) r--; 

			// l과 r이 교차하면 반복문 종료
            if (l >= r) break;

			// 대소문자 구분 없이 비교 -> 다르면 false 반환
            if (tolower(s[l++]) != tolower(s[r--])) return false;
        }

		// 모든 문자가 일치하면 true 반환
        return true;
    }
};