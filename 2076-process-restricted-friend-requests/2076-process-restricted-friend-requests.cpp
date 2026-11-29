class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        vector<int> parent(n);
        iota(parent.begin(), parent.end(), 0);
        vector<int> rank(n, 0);

        auto find = [&](auto& self, int x) -> int {
            if (parent[x] != x) {
                parent[x] = self(self, parent[x]);
            }
            return parent[x];
        };

        auto unite = [&](int a, int b) -> void {
            a = find(find, a);
            b = find(find, b);
            if (a == b) return;
            if (rank[a] < rank[b]) swap(a, b);
            parent[b] = a;
            if (rank[a] == rank[b]) rank[a]++;
        };

        vector<bool> ans;
        ans.reserve(requests.size());

        for (const auto& req : requests) {
            int r1 = find(find, req[0]);
            int r2 = find(find, req[1]);

            if (r1 == r2) {
                ans.push_back(true);
                continue;
            }

            bool can_merge = true;
            for (const auto& res : restrictions) {
                int x = find(find, res[0]);
                int y = find(find, res[1]);

                if ((x == r1 && y == r2) || (x == r2 && y == r1)) {
                    can_merge = false;
                    break;
                }
            }

            if (can_merge) {
                unite(r1, r2);
                ans.push_back(true);
            } else {
                ans.push_back(false);
            }
        }

        return ans;
    }
};