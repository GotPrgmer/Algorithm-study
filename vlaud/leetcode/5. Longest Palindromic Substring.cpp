#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

// 매내처 알고리즘

class Solution {
public:
    string longestPalindrome(string s) {
        string t;

        /*
        문자열을 다음과 같이 개조
        abcba -> #a#b#c#b#a

        이유: 회문에는 abba같은 짝수 길이의 회문도 존재하기에 짝수 길이의 회문을 감지하려면 사이에 임의의 문자를 넣어 #a#b#b#a# 감지해야함

        */
        for (char& c : s)
        {
            t += string("#") + c;
        }
        t += "#";

        vector<int> p = man(t); // 각 인덱스 위치 회문 길이 배열

        int c = 0, len = 0;
        for (int i = 0; i < t.size(); i++)
        {
            // 최대 길이 회문의 가운데 탐색
            if (len < p[i] - 1)
            {
                len = p[i] - 1;
                c = i;
            }
        }

        // 최대 길이 회문의 왼쪽 탐색
        int l = (c - len) / 2;

        // 왼쪽에서 시작하는 len 길이의 부분문자열 반환
        return s.substr(l, len);

    }
    // 시간 복잡도 O(n)
    vector<int> man(string& s)
    {
        const int n = s.size();
        // 회문 길이 배열 생성
        vector<int> p(n);

        // r: 최대 오른쪽, c: 중앙
        int r = 0, c = 0;

        for (int i = 1; i < n; i++)
        {
            // 오른쪽이 현재 인덱스보다 크다면 현재 p[i]의 값을 미리 이전 왼쪽 회문 길이와, 오른쪽 예상 회문 길이 중 최소로 갱신
            if (i < r) p[i] = min(r - i, p[2 * c - i]);
            while (0 <= i - p[i] && i + p[i] < n && s[i - p[i]] == s[i + p[i]]) p[i]++; // 양쪽 문자가 같으면 p[i] 상승

            // 최대 길이 회문의 오른쪽과 가운데 갱신
            if (r < i + p[i])
            {
                r = i + p[i];
                c = i;
            }
        }

        // p에는 각 인덱스 자리에 해당하는 회문 최대 길이+1이 저장됨
        return p;
    }
};