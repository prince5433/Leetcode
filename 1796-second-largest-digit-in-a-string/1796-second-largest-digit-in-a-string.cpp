class Solution {
public:
    int secondHighest(string s) {

        // Set automatically unique elements store karta hai
        // aur default ascending order mein maintain karta hai.
        set<int> st;

        for(char c : s) {

            // Check karo ki current character digit hai ya nahi.
            if(isdigit(c)) {

                // Character digit ko integer mein convert karke insert karo.
                // Set duplicates automatically remove kar deta hai.
                st.insert(c - '0');
            }
        }

        // Agar 2 se kam unique digits hain,
        // toh second largest digit exist nahi karega.
        if(st.size() < 2) return -1;

        // rbegin() reverse traversal ka starting point hai.
        // Ye set ka largest element return karta hai.
        auto it = st.rbegin();

        // Reverse iterator mein it++ karne par next smaller element milta hai.
        // Isliye largest ke baad second largest par pahunch jayenge.
        it++;

        // Second largest unique digit return karo.
        return *it;
    }
};

// Time Complexity: O(N log 10) = O(N)
// Space Complexity: O(1), maximum 10 unique digits store honge.