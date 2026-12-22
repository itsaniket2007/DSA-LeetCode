class Solution {
public:
    int minDeletion(string s, int k) {
        int c[26] = {};
        for (char x : s) c[x - 'a']++;
        sort(c, c + 26);
        return accumulate(c, c + 26 - k, 0);
    }
};