
class Solution {
public:
    vector<int> parent;
    vector<int> rank;

    // FIND: Kisi bhi index ka ultimate parent (representative) find karta hai.
    int find(int x) {

        // Agar node khud apna parent hai, toh wahi component ka leader hai.
        if(parent[x] == x) return x;

        // Path Compression:
        // Recursively ultimate parent find karo aur directly parent[x] mein store karo.
        // Isse future find operations faster ho jaate hain.
        return parent[x] = find(parent[x]);
    }

    // UNION BY RANK:
    // Do indices ke components ko merge karta hai.
    void Union(int a, int b) {

        // Dono indices ke ultimate parents find karo.
        a = find(a);
        b = find(b);

        // Agar dono ka parent same hai, toh already same component mein hain.
        // Dobara merge karne ki zarurat nahi hai.
        if(a == b) return;

        // Smaller/equal rank wale tree ko larger rank wale tree ke neeche attach karo.
        // Isse DSU tree ki height controlled rehti hai.
        if(rank[a] <= rank[b]) {
            parent[a] = b;
            rank[b]++;
        }
        else {
            parent[b] = a;
            rank[a]++;
        }
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {

        int n = s.size();

        // Initially har index apne separate component mein hoga.
        parent.resize(n);
        rank.assign(n, 0);

        for(int i = 0; i < n; i++) {
            parent[i] = i;
        }

        // Har given pair ke indices ko same component mein merge karo.
        // Agar (0, 3) aur (3, 2) diye hain,
        // toh 0, 3 aur 2 indirectly bhi ek doosre se swap kar sakte hain.
        for(auto& p : pairs) {
            Union(p[0], p[1]);
        }

        // root -> us component ke saare indices
        unordered_map<int, vector<int>> mp;

        // Har index ka ultimate parent find karke uski component list mein add karo.
        for(int i = 0; i < n; i++) {
            mp[find(i)].push_back(i);
        }

        // Ab har connected component ko independently process karenge.
        for(auto& [root, indices] : mp) {

            string chars = "";

            // Current component ke saare characters collect karo.
            // Har index ka character original string se uthayenge.
            for(int idx : indices) {
                chars += s[idx];
            }

            // Characters ko ascending order mein sort karo.
            // Lexicographically smallest arrangement ke liye smallest character
            // ko smallest index par place karna hai.
            sort(chars.begin(), chars.end());

            // Component ke indices ascending order mein hain,
            // kyunki humne unhe i = 0 se n-1 iterate karke map mein insert kiya tha.
            //
            // Ab sorted characters ko sorted indices par place kar do.
            for(int k = 0; k < indices.size(); k++) {
                s[indices[k]] = chars[k];
            }
        }

        // Saare components independently optimize ho chuke hain.
        return s;
    }
};

/*
TIME COMPLEXITY:

Let:
N = length of string
P = number of given pairs
K = size of a particular connected component

1. DSU initialization:
   O(N)

2. Processing all pairs using Union:
   O(P * alpha(N))

3. Finding components and storing indices:
   O(N * alpha(N))

4. Collecting and sorting characters:
   For a component of size K: O(K log K)

   Across all components:
   O(N log N) in the worst case.

5. Placing sorted characters back:
   O(N)

OVERALL TIME COMPLEXITY:
O(N + P * alpha(N) + N log N)

SPACE COMPLEXITY:

1. Parent and rank arrays: O(N)
2. Unordered map storing indices: O(N)
3. Temporary character strings: O(N) total

OVERALL AUXILIARY SPACE:
O(N)
*/
