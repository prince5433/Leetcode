
class Solution {
public:

    // Check karenge ki current n x n region ke saare elements same hain ya nahi.
    bool isallSame(vector<vector<int>>& grid, int x, int y, int n) {

        // Top-left element ko reference value maan lo.
        int val = grid[x][y];

        // Current region ke har element ko check karo.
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

        // Agar current region ke saare elements same hain,
        // toh further divide karne ki zarurat nahi hai.
        if(isallSame(grid, x, y, n)) {

            // Leaf node create karo.
            // val = common value, isLeaf = true.
            return new Node(grid[x][y], true);
        }

        else {

            // Region mixed hai, isliye internal node create karenge.
            // Internal node ki val arbitrary ho sakti hai.
            Node* root = new Node(1, false);

            // Current region ko 4 equal parts mein divide karenge.
            // Har child region ka size n/2 x n/2 hoga.

            // Top-left: Starting row aur column same rahenge.
            root->topLeft = solve(grid, x, y, n/2);

            // Top-right: Column ko n/2 se shift karenge.
            root->topRight = solve(grid, x, y + n/2, n/2);

            // Bottom-left: Row ko n/2 se shift karenge.
            root->bottomLeft = solve(grid, x + n/2, y, n/2);

            // Bottom-right: Row aur column dono shift karenge.
            root->bottomRight = solve(grid, x + n/2, y + n/2, n/2);

            // Chaaro children attach karne ke baad root return karo.
            return root;
        }
    }

    Node* construct(vector<vector<int>>& grid) {

        // Initially poori grid ko ek single region maanenge.
        return solve(grid, 0, 0, grid.size());
    }
};

/*
TIME COMPLEXITY:
O(N^2 * log N)

- Har recursion level par total scanned area O(N^2) hota hai.
- Total recursion levels O(log N) hain.
- Isliye total TC = O(N^2 * log N).

AUXILIARY SPACE:
O(log N)

- Recursion ki maximum depth O(log N) hai.
- Ye constructed QuadTree ko exclude karta hai.

OUTPUT SPACE:
O(N^2)

- Worst case mein QuadTree mein O(N^2) nodes create ho sakte hain.
*/
