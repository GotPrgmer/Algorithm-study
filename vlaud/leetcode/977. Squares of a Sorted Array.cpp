#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    vector<int> sortedSquares(vector<int>& nums) {
        int n = nums.size();

        // 배열 생성
        vector<int> res(n, 0);

        int l = 0, r = n - 1;

        // 뒤에서부터 차례로 제곱이 큰 원소부터 채워넣음
        for (int i = n - 1; i >= 0; i--) {
            if (abs(nums[l]) > abs(nums[r])) {
                res[i] = nums[l] * nums[l];
                l++;
            }
            else {
                res[i] = nums[r] * nums[r];
                r--;
            }
        }
        return res;
    }
};