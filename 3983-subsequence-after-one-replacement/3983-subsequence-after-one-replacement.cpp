
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {

        int n = s.size();
        int m = t.size();

        // leftFirstFreeIdx[i] batayega:
        // s ke index i tak matching karne ke baad,
        // t mein next available index kya hoga.
        //
        // Initially 100001 rakha hai, jo indicate karta hai
        // ki abhi tak valid matching nahi mili.
        vector<int> leftFirstFreeIdx(n, 100001);

        int j = 0;

        // STEP 1: Left to Right matching.
        // Greedily s ke characters ko t ke characters se match karo.
        for(int i = 0; i < n; i++) {

            // Jab tak t[j] aur s[i] match nahi karte,
            // t mein aage search karte raho.
            while(j < m && t[j] != s[i]) {
                j++;
            }

            // Agar t ke saare characters consume ho gaye,
            // toh aage matching possible nahi hai.
            if(j == m) {
                break;
            }

            // Current s[i] ne t[j] ko match kar liya.
            // Next available t index j+1 hoga.
            leftFirstFreeIdx[i] = j + 1;

            j++;
        }

        // rightFirstFreeIdx[i] batayega:
        // s ke index i se right side matching karne ke baad,
        // t mein next available index kya hoga.
        //
        // -1 indicate karta hai ki valid matching nahi mili.
        vector<int> rightFirstFreeIdx(n, -1);

        j = m - 1;

        // STEP 2: Right to Left matching.
        // Ab t ko bhi right se left match karenge.
        for(int i = n - 1; i >= 0; i--) {

            // Jab tak t[j] aur s[i] match nahi karte,
            // t mein left side search karte raho.
            while(j >= 0 && t[j] != s[i]) {
                j--;
            }

            // Agar t ke saare characters consume ho gaye,
            // toh matching possible nahi hai.
            if(j < 0) {
                break;
            }

            // Current s[i] ne t[j] ko match kar liya.
            // Ab left side mein next available index j-1 hoga.
            rightFirstFreeIdx[i] = j - 1;

            j--;
        }

        // STEP 3: Har index i ko candidate maan kar check karo
        // ki sirf s[i] ko increment karke t complete ho sakta hai ya nahi.
        for(int i = 0; i < n; i++) {

            // i se pehle wale characters se matching ke baad
            // t ka next available index.
            //
            // Agar i == 0 hai toh left side mein koi character nahi,
            // isliye t ka starting index 0 hoga.
            int leftFree = (i - 1 >= 0)
                           ? leftFirstFreeIdx[i - 1]
                           : 0;

            // i ke baad wale characters ki matching ke baad
            // t ka remaining available index.
            //
            // Agar i last index hai toh right side mein koi character nahi,
            // isliye t ka last index m-1 hoga.
            int rightFree = (i + 1 < n)
                            ? rightFirstFreeIdx[i + 1]
                            : m - 1;

            // Agar left matching ke baad next available index,
            // right matching ke remaining index se aage nahi hai,
            // toh beech mein t ka ek character s[i] se match
            // ya increment karke match ho sakta hai.
            if(leftFree <= rightFree) {
                return true;
            }
        }

        return false;
    }
};

/*
TIME COMPLEXITY: O(N + M)

1. Left to Right traversal: O(N + M).
   - i maximum N times move karta hai.
   - j maximum M times move karta hai.

2. Right to Left traversal: O(N + M).
   - i maximum N times move karta hai.
   - j maximum M times move karta hai.

3. Final checking: O(N).

Overall: O(N + M).

SPACE COMPLEXITY: O(N)

- leftFirstFreeIdx: O(N).
- rightFirstFreeIdx: O(N).
- Other variables: O(1).
*/
