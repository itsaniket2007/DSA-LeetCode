#include <algorithm>
#include <numeric>
#include <vector>

using namespace std;

class Solution {
public:
    int maxLength(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        int ans = 0;

        for (int i = 0; i < n; ++i) {
            long long prod = 1;
            int g = 0;
            long long l = 1;

            for (int j = i; j < n; ++j) {
                if (prod > 1000000000000LL / nums[j]) {
                    break;
                }
                prod *= nums[j];
                g = (g == 0) ? nums[j] : std::gcd(g, nums[j]);
                l = lcm(l, static_cast<long long>(nums[j]));

                if (prod == l * g) {
                    ans = max(ans, j - i + 1);
                }
            }
        }

        return ans;
    }

private:
    long long lcm(long long a, long long b) {
        return (a / std::gcd(a, b)) * b;
    }
};