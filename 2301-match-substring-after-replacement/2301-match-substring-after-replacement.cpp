
class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {

        int m = s.length();
        int n = sub.length();

        // Step 1: Mapping store karne ke liye hashmap banao.
        // mp[from] mein saare characters store honge
        // jinmein 'from' character replace ho sakta hai.
        //
        // Unordered_set use kar rahe hain taaki kisi replacement
        // character ko efficiently check kar sakein.
        unordered_map<char, unordered_set<char>> mp;

        for(auto it : mappings) {

            char from = it[0];
            char to = it[1];

            // Example: ['f', 'e']
            // Matlab sub mein 'f' hai toh s mein 'e' allowed hai.
            mp[from].insert(to);
        }

        // Step 2: String s mein sub ki possible starting positions check karo.
        // i + n <= m hona chahiye taaki substring boundary ke andar rahe.
        for(int i = 0; i <= m - n; i++) {

            // Initially assume karo ki current substring match karega.
            bool found = true;

            // Step 3: sub ke har character ko corresponding
            // s ke character ke saath compare karo.
            for(int j = 0; j < n; j++) {

                char c1 = sub[j];
                char c2 = s[i + j];

                // CASE 1:
                // Dono characters already same hain.
                // Toh replacement ki zarurat nahi hai.
                //
                // CASE 2:
                // Characters different hain.
                // Check karo ki c1 ko c2 mein replace karna allowed hai ya nahi.
                if(c1 != c2 && !mp[c1].count(c2)) {

                    // Replacement allowed nahi hai,
                    // toh current starting position invalid hai.
                    found = false;
                    break;
                }
            }

            // Agar saare characters match ho gaye,
            // toh valid substring mil gaya.
            if(found) {
                return true;
            }
        }

        // Kisi bhi starting position par valid match nahi mila.
        return false;
    }
};

/*
TIME COMPLEXITY: O(M * N) average

M = s.length()
N = sub.length()

1. Mapping create karna: O(K) average.
   K = mappings.size().

2. Starting positions: O(M - N + 1).

3. Har starting position par N characters check honge.
   Hashmap + unordered_set lookup average O(1).

Overall: O(K + (M - N + 1) * N).

SPACE COMPLEXITY: O(K)

- Hashmap mein mappings store hoti hain.
- Total distinct replacement pairs maximum K ho sakte hain.
*/
