// Created by oportunitas at 2026/11/29 10:15
// leetgo: 1.4.18
// https://leetcode.com/problems/maximum-billboard-revenue/
// https://leetcode.com/contest/weekly-contest-530/problems/maximum-billboard-revenue/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    /*
        dp problem   
    */
    long long maxRevenue(vector<int>& positions, vector<int>& revenue, int gap, int boost) {
        using i64 = int64_t; const i64 n {ssize(positions)};

        // to find index of value at most v or at least v
        auto atmost {[&](i64 v) -> i64 {
            return ranges::upper_bound(positions, v) - positions.begin() - 1;
        }}; auto atleast {[&](i64 v) -> i64 {
            return ranges::lower_bound(positions, v) - positions.begin();
        }};

        // precompute dp arrays for both ways, which will be considered later for the digital
        // billboard
        vector<i64> prefix(n + 1, 0);
        for (i64 r = 0; r < n; ++r) {
            i64 l = atmost(positions[r] - gap);
            prefix[r+1] = max<i64>(prefix[r], revenue[r] + prefix[l+1]);
        } // we can stop here and return if there's no digital billboards
        vector<i64> suffix(n + 1, 0);
        for (i64 l = n - 1; l >= 0; --l) {
            i64 r = atleast(positions[l] + gap);
            suffix[l] = max<i64>(suffix[l+1], revenue[l] + suffix[r]);
        }

        // consider the digital billboard and find best location
        const i64 digital_gap {2LL * gap}; i64 best = prefix[n];
        for (i64 i = 0; i < n; ++i) {
            i64 l = atmost(positions[i] - digital_gap);
            i64 r = atleast(positions[i] + digital_gap);
            best = max<i64>(best, i64{boost} * revenue[i] + prefix[l + 1] + suffix[r]);
        } return best;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> positions = LeetCodeIO::deserialize<vector<int>>(cin);
		vector<int> revenue = LeetCodeIO::deserialize<vector<int>>(cin);
		int gap = LeetCodeIO::deserialize<int>(cin);
		int boost = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.maxRevenue(positions, revenue, gap, boost);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
