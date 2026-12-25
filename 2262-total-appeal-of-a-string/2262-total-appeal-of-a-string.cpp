class Solution {
public:
    typedef long long ll;

    long long appealSum(string s) {
        int n = s.size();

        // last[ch] batayega ki character ki last occurrence
        // kis index par thi. Initially -1 means character abhi nahi aaya.
        vector<int> last(26, -1);

        ll result = 0;

        for(int i = 0; i < n; i++) {
            int ch = s[i] - 'a';

            // Left choices:
            // Current character ki previous occurrence ke baad
            // se lekar current index tak kitne starting points possible hain.
            int left = i - last[ch];

            // Right choices:
            // Current index se lekar last index tak kitne ending points possible hain.
            int right = n - i;

            // left * right subarrays mein current character present hoga
            // aur iski latest occurrence index i hogi.
            // Isliye ye character un sab subarrays ke appeal mein 1 contribute karega.
            result += 1LL * left * right;

            // Current occurrence ko future iterations ke liye save karo.
            last[ch] = i;
        }

        return result;
    }
};

// Time Complexity: O(N)
// Space Complexity: O(1) because last array always has 26 elements.