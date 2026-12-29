class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        // prereq[v] stores the bitmask of all nodes that must come before v
        vector<int> prereq(n, 0);
        for (const auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];
            prereq[v] |= (1 << u);
        }

        int totalMasks = 1 << n;
        // Initialize with -1 to represent unreachable states
        vector<int> dp(totalMasks, -1);
        dp[0] = 0;

        for (int mask = 0; mask < totalMasks; ++mask) {
            if (dp[mask] == -1) continue;

            // Current 1-based position for the next node to be placed
            int pos = __builtin_popcount(mask) + 1;

            for (int i = 0; i < n; ++i) {
                // Check if node i is not yet visited AND all its prerequisites are visited
                if (!(mask & (1 << i)) && ((mask & prereq[i]) == prereq[i])) {
                    int nextMask = mask | (1 << i);
                    dp[nextMask] = max(dp[nextMask], dp[mask] + score[i] * pos);
                }
            }
        }

        return dp[totalMasks - 1];
    }
};
