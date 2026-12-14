
class Solution {
public:
    int m, n;

    // dp[r][c] store karega:
    // Cell (r,c) ko top banane par maximum pyramid height kitni ho sakti hai.
    vector<vector<int>> dp;

    int solve(int r, int c, vector<vector<int>>& grid) {

        // Base Case:
        // 1. Grid ke bahar chale gaye.
        // 2. Current cell fertile nahi hai (0 hai).
        //
        // In teeno cases mein pyramid aage extend nahi ho sakta.
        if(r >= m || r < 0 || c < 0 || c >= n || grid[r][c] == 0) {
            return 0;
        }

        // Agar current cell ka answer already calculate hai,
        // toh dobara recursion chalane ki zarurat nahi.
        if(dp[r][c] != -1) {
            return dp[r][c];
        }

        // Current cell ke neeche 3 possible positions check karo:
        //
        //      (r,c)
        //      / | \
        //     /  |  \
        // (r+1,c-1) (r+1,c) (r+1,c+1)
        //
        // Pyramid tabhi extend ho sakta hai jab teeno directions
        // mein required fertile structure available ho.

        int dl = solve(r + 1, c - 1, grid); // Down Left
        int d  = solve(r + 1, c, grid);     // Down
        int dr = solve(r + 1, c + 1, grid);// Down Right

        // Minimum isliye le rahe hain kyunki pyramid ki height
        // teeno downward directions ki minimum height par depend karti hai.
        //
        // +1 current cell ki height represent karta hai.
        return dp[r][c] = 1 + min({dl, d, dr});
    }

    int countPyramid(vector<vector<int>>& grid) {

        // Har new orientation ke liye DP reset karna zaroori hai,
        // kyunki grid reverse hone par structure change ho jata hai.
        dp.assign(m, vector<int>(n, -1));

        int total = 0;

        // Har fertile cell ko possible pyramid top maan kar check karo.
        for(int r = 0; r < m; r++) {
            for(int c = 0; c < n; c++) {

                if(grid[r][c] == 1) {

                    // Current cell ko top maan kar maximum height find karo.
                    int maxHeight = solve(r, c, grid);

                    // Height 1 ka matlab sirf single cell hai,
                    // jo pyramid count nahi hota.
                    //
                    // Agar height 3 hai, toh:
                    // Height 2 ka pyramid + Height 3 ka pyramid.
                    //
                    // Isliye total additional pyramids = maxHeight - 1.
                    total += maxHeight - 1;
                }
            }
        }

        return total;
    }

    int countPyramids(vector<vector<int>>& grid) {

        m = grid.size();
        n = grid[0].size();

        // Step 1: Original grid mein downward pyramids count karo.
        int ans = countPyramid(grid);

        // Step 2: Grid ko vertically reverse karo.
        // Ab original downward pyramids upward pyramids ban jayenge.
        reverse(grid.begin(), grid.end());

        // Step 3: Reversed grid mein bhi downward pyramids count karo.
        // Ye original grid ke upward pyramids ke equal hain.
        ans += countPyramid(grid);

        return ans;
    }
};

/*
TIME COMPLEXITY: O(M * N)

1. countPyramid():
   - Har cell par ek baar iteration: O(M*N).
   - Memoization ke kaaran solve(r,c) har cell ke liye
     maximum ek baar calculate hota hai.
   - Har cell se 3 recursive calls hain, but cached calls O(1) hain.

   Overall: O(M*N).

2. countPyramids():
   - First orientation: O(M*N).
   - Grid reverse: O(M).
   - Second orientation: O(M*N).

   Overall: O(M*N).

SPACE COMPLEXITY: O(M * N)

- DP matrix: O(M*N).
- Recursion stack: O(M) worst case.
- Overall: O(M*N).
*/
