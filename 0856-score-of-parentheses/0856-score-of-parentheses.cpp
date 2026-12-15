
class Solution {
public:
    int scoreOfParentheses(string s) {

        // Current nesting level track karenge.
        // Opening bracket par depth increase,
        // closing bracket par depth decrease hogi.
        int depth = 0;

        // Final parentheses score store karega.
        int score = 0;

        for(int i = 0; i < s.size(); i++) {

            // CASE 1: Opening bracket
            if(s[i] == '(') {

                // Ek new nested level start ho gaya.
                depth++;
            }

            // CASE 2: Closing bracket
            else {

                // Current pair close ho raha hai,
                // isliye pehle depth decrease karenge.
                depth--;

                // Agar immediately previous character '(' tha,
                // toh direct "()" pair mila hai.
                if(s[i-1] == '(') {

                    // Depth d par "()" ka contribution 2^depth hota hai.
                    // Bit shifting: 1 << depth = 2^depth.
                    score += (1 << depth);
                }
            }
        }

        return score;
    }
};

/*
TIME COMPLEXITY: O(N)
- String ko exactly ek baar traverse karte hain.
- Har character par O(1) operation hota hai.

SPACE COMPLEXITY: O(1)
- Sirf depth aur score variables use ho rahe hain.
*/
