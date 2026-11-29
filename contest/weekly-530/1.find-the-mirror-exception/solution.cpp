// Created by oportunitas at 2026/11/29 10:15
// leetgo: 1.4.18
// https://leetcode.com/problems/find-the-mirror-exception/
// https://leetcode.com/contest/weekly-contest-530/problems/find-the-mirror-exception/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int findMirrorException(vector<int>& nums) {
        array<bool, 101> present {};
        for (const auto& num : nums) present[num] = true;

        for (const auto& num : nums) {
            int rev = stoi(to_string(num) | views::reverse | ranges::to<string>());
            if (!present[rev]) return num;
        } return -1;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.findMirrorException(nums);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
