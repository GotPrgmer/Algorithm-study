#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int threeSumClosest(vector<int>& nums, int target) {
        const int n = nums.size();
        sort(begin(nums), end(nums));

        int res = nums[0] + nums[1] + nums[2]; // 초기값은 임의의 원소 3개의 합으로 함

        int i = 0;
        while (i < n - 2) // 3개의 합이므로 뒤에 2개 인덱스는 탐색 필요 없음
        {
            int x = nums[i];
            int l = i + 1, r = n - 1; // i 현재 탐색 인덱스의 바로 다음과 맨 끝까지 투 포인터 탐색

            while (l < r)
            {
                int sum = nums[l] + nums[r] + x; // 3 원소의 합

                // 만약 target ~ res의 차이보다 적다면 res 새로 갱신
                if (abs(target - res) > abs(target - sum)) res = sum;

                // 세 원소의 합이 target이면 바로 리턴
                if (sum == target) return target;
                else if (sum < target) l++;
                else r--;
            }

            // 현재 탐색 원소와 중복되는 원소는 스킵
            while (i < n && nums[i] == x) i++;
        }

        return res;
    }
};