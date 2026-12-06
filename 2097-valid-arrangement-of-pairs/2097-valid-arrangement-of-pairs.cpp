
class Solution {
public:

    // Hierholzer's Algorithm:
    // Har directed edge ko exactly ek baar traverse karna hai.
    void dfs(unordered_map<int, list<int>>& adj,
             int u,
             vector<int>& eulerpath) {

        // Jab tak current vertex se outgoing edges available hain,
        // unhe ek-ek karke consume karte jao.
        while(!adj[u].empty()) {

            // Front edge select karo.
            int v = adj[u].front();

            // Edge u -> v ko remove kar do.
            // Isse ensure hoga ki same edge dobara use nahi hogi.
            adj[u].pop_front();

            // Ab destination vertex se aage explore karo.
            dfs(adj, v, eulerpath);
        }

        // Jab current vertex se koi outgoing edge nahi bachi,
        // tab ise Euler path mein add karo.
        // Ye postorder insertion hai, isliye end mein reverse karenge.
        eulerpath.push_back(u);
    }

    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {

        unordered_map<int, list<int>> adj;
        unordered_map<int, int> indegree, outdegree;

        // Step 1: Directed graph construct karo.
        for(auto& edge : pairs) {

            int u = edge[0];
            int v = edge[1];

            // Directed edge u -> v.
            adj[u].push_back(v);

            // u se ek outgoing edge increase hui.
            outdegree[u]++;

            // v mein ek incoming edge increase hui.
            indegree[v]++;
        }

        // Step 2: Starting node find karo.
        // Eulerian Path mein:
        // start node ka outdegree = indegree + 1 hota hai.
        int startnode = pairs[0][0];

        for(auto& [node, degree] : outdegree) {

            if(outdegree[node] - indegree[node] == 1) {
                startnode = node;
                break;
            }
        }

        // Step 3: Hierholzer's Algorithm se Euler path nikalo.
        vector<int> eulerpath;

        dfs(adj, startnode, eulerpath);

        // DFS mein vertices reverse order mein store hue hain.
        reverse(eulerpath.begin(), eulerpath.end());

        // Step 4: Consecutive vertices ko edges mein convert karo.
        vector<vector<int>> result;

        for(int i = 0; i < (int)eulerpath.size() - 1; i++) {

            result.push_back({
                eulerpath[i],
                eulerpath[i + 1]
            });
        }

        return result;
    }
};

/*
TIME COMPLEXITY: O(E)

- Graph construction: O(E) average.
- Har edge exactly ek baar remove/traverse hoti hai: O(E).
- Euler path reverse: O(E).
- Result construction: O(E).

Overall: O(E) average.

SPACE COMPLEXITY: O(V + E)

- Adjacency list: O(V + E).
- Euler path: O(E).
- Recursion stack: O(E) worst case.
- Result: O(E).

Overall: O(V + E).
*/
