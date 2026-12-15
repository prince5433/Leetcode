
class Solution {
public:
    int scoreOfParentheses(string s) {

        // Current nested parentheses ka score maintain karenge.
        int score = 0;

        // Stack previous level ka score store karega.
        vector<int> vec;

        for(int i = 0; i < s.size(); i++) {

            // CASE 1: Opening bracket
            if(s[i] == '(') {

                // Current level ka score save kar lo,
                // kyunki ab ek new nested level start hone wala hai.
                vec.push_back(score);

                // New level ka score zero se start hoga.
                score = 0;
            }

            // CASE 2: Closing bracket
            else {

                // CASE 2.1: Direct "()" mila.
                // Is pair ka score 1 hota hai.
                if(s[i-1] == '(') {

                    // Previous level ka score + 1.
                    score = vec.back() + 1;
                }

                // CASE 2.2: Nested parentheses "(A)" mile.
                // Iska score 2 * A hota hai.
                else {

                    // Current nested score ko double karo
                    // aur previous level ke score mein add karo.
                    score = vec.back() + (2 * score);
                }

                // Current nested level complete ho gaya.
                // Ab previous level par return karenge.
                vec.pop_back();
            }
        }

        // Complete balanced parentheses string ka final score.
        return score;
    }
};

/*
TIME COMPLEXITY: O(N)
- String ko ek baar traverse karte hain.
- Har character par push/pop maximum once hota hai.

SPACE COMPLEXITY: O(N)
- Worst case mein saare characters opening brackets ho sakte hain.
- Vector stack maximum O(N) elements store kar sakta hai.
*/
