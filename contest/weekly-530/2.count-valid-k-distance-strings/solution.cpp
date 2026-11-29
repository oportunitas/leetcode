// Created by oportunitas at 2026/11/29 10:15
// leetgo: 1.4.18
// https://leetcode.com/problems/count-valid-k-distance-strings/
// https://leetcode.com/contest/weekly-contest-530/problems/count-valid-k-distance-strings/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int countValidStrings(int n, int k) {
        using i64 = int64_t; const i64 mod = 1'000'000'007;
        auto ipow {[&] (i64 base, i64 exp) {
            i64 res = 1;
            base % mod;
            while (exp > 0) {
                if (exp & 1) res = res * base % mod;
                base = base * base % mod;
                exp >>= 1;
            } return res;
        }}; return static_cast<int>(ipow(26, k) * ipow(25, (n - k)) % mod);
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int n = LeetCodeIO::deserialize<int>(cin);
		int k = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.countValidStrings(n, k);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
