#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <string>

using namespace std;

class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        vector<vector<string>> res;
        unordered_map<string, vector<string>> mp; // 키: 정렬 문자열, 값: 문자열

        for (string& s : strs)
        {
            // 문자열 정렬 후 정렬된 문자열이 같은 문자열들을 같은 키에 삽입
            string t = s;
            sort(begin(t), end(t));
            mp[t].emplace_back(s);
        }

        for (auto& [e, sst] : mp)
        {
            // res에 모든 문자열 배열들 삽입
            res.emplace_back(sst);
        }
        return res;
    }
};