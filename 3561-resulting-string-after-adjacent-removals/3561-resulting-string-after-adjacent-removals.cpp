
class Solution {
public:
    string resultingString(string s) {
        stack<char> st;

        for(char c : s) {

            // Alphabet circular hai:
            // a-z aur z-a bhi consecutive hain.
            if(!st.empty() &&
               (abs(st.top() - c) == 1 || abs(st.top() - c) == 25)) {

                // Dono adjacent characters remove ho jayenge.
                // Current character bhi consume ho gaya,
                // isliye ise push nahi karna hai.
                st.pop();
            }
            else {
                // Koi removable pair nahi mila toh character save karo.
                st.push(c);
            }
        }

        string ans = "";

        // Remaining characters reverse order mein milenge.
        while(!st.empty()) {
            ans += st.top();
            st.pop();
        }

        reverse(ans.begin(), ans.end());

        return ans;
    }
};

/*
TIME COMPLEXITY: O(N)
- Har character maximum ek baar push aur ek baar pop hota hai.
- Final string construction and reverse O(N).

SPACE COMPLEXITY: O(N)
- Stack mein maximum N characters store ho sakte hain.
*/
