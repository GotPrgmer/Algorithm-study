#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int myAtoi(string s) {
        const int n = s.size();

        int idx = 0;
        while (idx < n && s[idx] == ' ') ++idx; // 공백 스킵
        if (idx == n) return 0; // 전부 공백이면 0 반환

        int sign = 1; // 부호
        long sum = 0; // 합계

        // 부호 체크
        if (s[idx] == '+') idx++;
        else if (s[idx] == '-')
        {
            sign = -1;
            idx++;
        }

        for (; isdigit(s[idx]) && idx < n; idx++)
        {
            // 현재 합에 10을 곱하고 현재 문자열의 숫자를 더함
            sum *= 10;
            sum += s[idx] - '0';

            // 범위를 벗어나면 int의 최소, 최대값 반환
            if (sum * sign < INT_MIN) return INT_MIN;
            else if (sum * sign > INT_MAX) return INT_MAX;

        }
        return sign * sum;
    }
};