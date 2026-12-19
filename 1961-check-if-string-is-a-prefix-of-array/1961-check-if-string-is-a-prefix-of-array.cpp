class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        string ans = "";

        // Words ko given order mein concatenate karte jao.
        for(string st : words) {
            ans += st;

            // Agar concatenated string exactly s ke equal hai,
            // toh words ka prefix successfully match ho gaya.
            if(ans == s) return true;

            // Agar length s se exceed ya equal ho gayi,
            // lekin string match nahi hui, toh aage match possible nahi.
            if(ans.size() >= s.size()) return false;
        }

        // Saare words use karne ke baad bhi match nahi mila.
        return false;
    }
};

// Time Complexity: O(N + L)
// N = total length of all words processed
// L = length of s
// String concatenation and comparison can take O(L) per iteration;
// worst-case overall complexity can be O(W * L + N),
// where W is the number of words.

// Space Complexity: O(L) for ans (up to the length of s).