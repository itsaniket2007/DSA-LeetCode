class Solution {
public:
    long long appealSum(string s) {
        long long res = 0, cur = 0;
        int last[26] = {};
        for (int i = 0; i < s.size(); ++i) {
            int c = s[i] - 'a';
            cur += i + 1 - last[c];
            last[c] = i + 1;
            res += cur;
        }
        return res;
    }
};