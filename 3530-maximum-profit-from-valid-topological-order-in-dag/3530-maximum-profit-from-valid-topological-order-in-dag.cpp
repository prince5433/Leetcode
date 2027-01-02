class Solution {
public:
    int memo[1 << 22];

    int solve(int mask, int n, vector<int>& indegree,
              unordered_map<int, vector<int>>& adj,
              vector<int>& score) {

        // Base case:
        // Agar saare n nodes process ho chuke hain,
        // toh ek valid topological ordering complete ho gayi.
        if (mask == (1 << n) - 1) return 0;

        // Same mask ka answer pehle calculate ho chuka hai toh reuse karo.
        if (memo[mask] != -1) return memo[mask];

        // Current position = already selected nodes + 1.
        // Position 1 se start hoti hai.
        int pos = __builtin_popcount(mask) + 1;

        int best = 0;

        // Har node ko current position par rakhne ka try karenge.
        for (int i = 0; i < n; i++) {

            // Already selected node ko dobara select nahi kar sakte.
            if (mask & (1 << i)) continue;

            // Topological ordering mein node tabhi select ho sakta hai
            // jab uske saare prerequisites pehle select ho chuke hon.
            if (indegree[i] != 0) continue;

            // Current node select karne ke baad uske outgoing neighbours
            // ka indegree decrease hoga, kyunki unka ek prerequisite complete hua.
            for (int child : adj[i]) {
                indegree[child]--;
            }

            // Current node ko position pos dene par score:
            // score[i] * pos
            //
            // Ab current node ko mask mein add karke
            // remaining nodes ka maximum profit calculate karo.
            int current = score[i] * pos +
                solve(mask | (1 << i), n, indegree, adj, score);

            // Maximum profit wala valid ordering choose karo.
            best = max(best, current);

            // BACKTRACKING:
            // Recursive call ke baad indegree restore karo,
            // taaki doosre possible nodes try karte waqt graph ki
            // original state maintain rahe.
            for (int child : adj[i]) {
                indegree[child]++;
            }
        }

        // Current mask ka best answer memoize karo.
        return memo[mask] = best;
    }

    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {

        unordered_map<int, vector<int>> adj;
        vector<int> indegree(n, 0);

        // STEP 1: Directed graph aur indegree construct karo.
        for (auto& edge : edges) {

            int u = edge[0];
            int v = edge[1];

            // u -> v means u must appear before v.
            adj[u].push_back(v);

            // v ka ek prerequisite increase hua.
            indegree[v]++;
        }

        // STEP 2: Memoization initialize karo.
        memset(memo, -1, sizeof(memo));

        // STEP 3: Initially koi node selected nahi hai.
        // mask = 0 means empty topological ordering.
        return solve(0, n, indegree, adj, score);
    }
};

// TC: O(2^N * N + 2^N * E)
// SC: O(2^N + N + E)