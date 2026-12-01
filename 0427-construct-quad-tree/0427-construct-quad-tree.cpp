
class Solution {
public:

    // Check karenge ki current n x n region ke saare elements same hain ya nahi.
    bool isallSame(vector<vector<int>>& grid, int x, int y, int n) {

        // Current region ke top-left element ko reference maan lo.
        int val = grid[x][y];

        // Current region ke har cell ko check karo.
        for(int i = x; i < x + n; i++) {
            for(int j = y; j < y + n; j++) {

                // Ek bhi element different mila toh region uniform nahi hai.
                if(grid[i][j] != val) return false;
            }
        }

        // Saare elements same hain.
        return true;
    }

    Node* solve(vector<vector<int>>& grid, int x, int y, int n) {

        // Case 1: Agar current region ke saare elements same hain,
        // toh humein further divide karne ki zarurat nahi hai.
        if(isallSame(grid, x, y, n)) {

            // Ek leaf node create karo.
            // val = region ki common value
            // isLeaf = true, kyunki iske further children nahi honge.
            return new Node(grid[x][y], true);
        }

        else {

            // Case 2: Region mein different values hain.
            // Isliye current node ek internal node hoga.
            Node* root = new Node(1, false);

            // Current n x n region ko 4 equal parts mein divide karo.
            // Har part ka size n/2 x n/2 hoga.

            // Top-left: Same starting row aur same starting column.
            root->topLeft = solve(grid, x, y, n/2);

            // Top-right: Column ko n/2 se shift kar do.
            root->topRight = solve(grid, x, y + n/2, n/2);

            // Bottom-left: Row ko n/2 se shift kar do.
            root->bottomLeft = solve(grid, x + n/2, y, n/2);

            // Bottom-right: Row aur column dono shift kar do.
            root->bottomRight = solve(grid, x + n/2, y + n/2, n/2);

            // Chaaro subtrees attach karne ke baad current root return karo.
            return root;
        }
    }

    Node* construct(vector<vector<int>>& grid) {

        // Initially poori grid ko ek single region maan kar process karo.
        // x = 0, y = 0, n = grid size.
        return solve(grid, 0, 0, grid.size());
    }
};
