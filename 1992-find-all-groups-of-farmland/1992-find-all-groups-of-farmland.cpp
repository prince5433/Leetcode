
class Solution {
public:
    int n, m;

    // 4-directional movement:
    // Down, Up, Right, Left.
    // Har farmland cell ke adjacent cells explore karenge.
    vector<pair<int,int>> dirs = {
        {1,0}, {-1,0}, {0,1}, {0,-1}
    };

    void bfs(vector<vector<int>>& grid,
             queue<pair<int,int>>& q,
             vector<vector<int>>& ans) {

        // BFS jis cell se start hua, wahi current group ka
        // top-left coordinate hoga.
        int top_i = q.front().first;
        int top_j = q.front().second;

        // Initially bottom-right bhi starting cell hi hai.
        int max_i = top_i;
        int max_j = top_j;

        // Step 1: Current connected farmland component explore karo.
        while(!q.empty()) {

            // Queue se current cell nikalo.
            auto [x, y] = q.front();
            q.pop();

            // Maximum row aur column update karte raho.
            // Eventually ye bottom-right coordinate dega.
            max_i = max(max_i, x);
            max_j = max(max_j, y);

            // Step 2: Current cell ke 4 neighbours explore karo.
            for(auto d : dirs) {

                int nx = x + d.first;
                int ny = y + d.second;

                // Check:
                // 1. Neighbour grid ke andar hona chahiye.
                // 2. Neighbour unexplored farmland (1) hona chahiye.
                if(nx >= 0 && ny >= 0 &&
                   nx < n && ny < m &&
                   grid[nx][ny] == 1) {

                    // Visited mark karo taaki same cell
                    // dobara queue mein insert na ho.
                    grid[nx][ny] = 2;

                    // Connected farmland cell ko BFS mein add karo.
                    q.push({nx, ny});
                }
            }
        }

        // Step 3: Current component complete ho gaya.
        // Format: {top row, left column, bottom row, right column}.
        ans.push_back({top_i, top_j, max_i, max_j});
    }

    vector<vector<int>> findFarmland(vector<vector<int>>& grid) {

        n = grid.size();
        m = grid[0].size();

        vector<vector<int>> ans;

        // BFS ke liye queue.
        queue<pair<int,int>> q;

        // Step 4: Pure grid ko traverse karo.
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < m; j++) {

                // Agar unexplored farmland mila,
                // toh ek naya connected component start hoga.
                if(grid[i][j] == 1) {

                    // Starting cell ko visited mark karo.
                    // Isse BFS mein duplicate insertion nahi hoga.
                    grid[i][j] = 2;

                    // Starting cell queue mein insert karo.
                    q.push({i, j});

                    // Current farmland group ka BFS chalao.
                    bfs(grid, q, ans);
                }
            }
        }

        return ans;
    }
};

/*
TIME COMPLEXITY: O(N * M)

- Outer nested loops: O(N*M).
- Har farmland cell maximum ek baar queue mein insert hota hai.
- Har cell ke maximum 4 neighbours check hote hain.
- Total BFS traversal: O(N*M).

Overall TC = O(N*M).

SPACE COMPLEXITY: O(N * M)

- Queue worst case mein O(N*M) cells store kar sakti hai.
- Direction array: O(1).
- Output ko exclude karke auxiliary space O(N*M).

Overall SC = O(N*M).
*/
