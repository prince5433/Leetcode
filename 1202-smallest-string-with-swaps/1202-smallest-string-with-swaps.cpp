class Solution {
public:
 vector<int> parent;
    vector<int> rank;

int find( int x) {
    // Returns the ultimate parent (representative) of node x
    // with path compression (flattening the tree for optimization)
    if (parent[x] == x) return x;
    return parent[x] = find( parent[x]);
}

// ✅ DSU — UNION by rank
void Union( int a, int b) {
    // Finds ultimate parents of both nodes
    a = find( a);
    b = find( b);

    // If both belong to same component → skip (to avoid cycle)
    if (a == b) return;

    // Attach smaller rank tree under larger rank tree
    if (rank[a] <= rank[b]) {
        parent[a] = b;
        rank[b]++;  // increment rank of the new root
    } else {
        parent[b] = a;
        rank[a]++;
    }
}
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();

        parent.resize(n);
        rank.assign(n, 0);
        for (int i = 0; i < n; i++)
            parent[i] = i;

        // Union for all pairs
        for (auto& p : pairs)
            Union(p[0], p[1]);

        // root -> indices in a group
        unordered_map<int, vector<int>> mp;
        for (int i = 0; i < n; i++)
            mp[find(i)].push_back(i);

        //sort characters of each group
        for (auto& [root, indices] : mp) {
            string chars;
            for (int idx : indices)
                chars += s[idx];

            sort(chars.begin(), chars.end());

            for (int k = 0; k < indices.size(); k++)
                s[indices[k]] = chars[k];
        }

        return s;
    }
};