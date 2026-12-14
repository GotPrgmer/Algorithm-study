#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int longestPalindrome(string s) {
        int mp[128] = {}; // 각 문자의 개수
        int odd = 0; // 홀수의 개수

        for (char& c : s)
        {
            // 매 순회 시 홀수의 개수를 센다
            if (++mp[c] % 2) odd++;
            else odd--;
        }

        // 홀수가 존재하면 문자열의 길이에 홀수개 문자 하나만 제외하고 모든 홀수 개의 문자 개수에서 1개씩 뺀다
        return odd ? s.size() - odd + 1 : s.size();
    }
};