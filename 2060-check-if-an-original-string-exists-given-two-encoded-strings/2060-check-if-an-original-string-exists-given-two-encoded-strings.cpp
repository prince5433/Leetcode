class Solution {
public:
    // dp[i][j][diff + 999] stores whether s1[i...] and s2[j...]
    // can represent the same original string with the current difference.
    int dp[41][41][1999];

    bool solve(int i, int j, int diff, string& s1, string& s2) {

        // Dono encoded strings completely process ho gayi.
        // Match tabhi possible hai jab koi unmatched wildcard na bacha ho.
        if(i == s1.length() && j == s2.length()) {
            return diff == 0;
        }

        // diff negative bhi ho sakta hai, isliye +999 offset use kiya.
        if(dp[i][j][diff + 999] != -1) {
            return dp[i][j][diff + 999];
        }

        // CASE 1: s1 mein number mila.
        // Number ka matlab original string mein utne unknown characters hain.
        if(i < s1.size() && isdigit(s1[i])) {
            int num = 0;

            // Encoded number maximum 3 digits ka ho sakta hai.
            // Har possible number interpretation try karte hain.
            for(int k = i; k < s1.size() && k < i + 3 && isdigit(s1[k]); k++) {
                num = num * 10 + (s1[k] - '0');

                // s1 ke wildcards badh gaye, isliye diff increase hoga.
                if(solve(k + 1, j, diff + num, s1, s2)) {
                    return dp[i][j][diff + 999] = true;
                }
            }
        }

        // CASE 2: s2 mein number mila.
        if(j < s2.size() && isdigit(s2[j])) {
            int num = 0;

            // s2 ke possible 1, 2 ya 3 digit numbers try karo.
            for(int k = j; k < s2.size() && k < j + 3 && isdigit(s2[k]); k++) {
                num = num * 10 + (s2[k] - '0');

                // s2 ke wildcards badhne se diff decrease hoga.
                if(solve(i, k + 1, diff - num, s1, s2)) {
                    return dp[i][j][diff + 999] = true;
                }
            }
        }

        // CASE 3: diff > 0 means s1 has extra unmatched wildcards.
        // s2 ka ek character un wildcards se match ho sakta hai.
        if(diff > 0 && j < s2.size() && isalpha(s2[j])) {
            if(solve(i, j + 1, diff - 1, s1, s2)) {
                return dp[i][j][diff + 999] = true;
            }
        }

        // CASE 4: diff < 0 means s2 has extra unmatched wildcards.
        // s1 ka ek character un wildcards se match ho sakta hai.
        if(diff < 0 && i < s1.size() && isalpha(s1[i])) {
            if(solve(i + 1, j, diff + 1, s1, s2)) {
                return dp[i][j][diff + 999] = true;
            }
        }

        // CASE 5: No unmatched wildcards.
        // Dono sides ke current characters equal hone chahiye.
        if(diff == 0 && i < s1.size() && j < s2.size() && s1[i] == s2[j]) {
            if(solve(i + 1, j + 1, diff, s1, s2)) {
                return dp[i][j][diff + 999] = true;
            }
        }

        // Koi bhi possible matching path nahi mila.
        return dp[i][j][diff + 999] = false;
    }

    bool possiblyEquals(string s1, string s2) {
        memset(dp, -1, sizeof(dp));
        return solve(0, 0, 0, s1, s2);
    }
};

// Time Complexity: O(N * M * D * 3)
// N = length of s1, M = length of s2
// D = number of possible diff values (bounded by the constraints).
// Each state tries at most 3 number interpretations per string.

// Space Complexity: O(N * M * D) for memoization + recursion stack.