class Solution {
public:
    int minDeletion(string s, int k) {
        int n = s.size();

        unordered_map<char, int> mp;

        // Har character ki frequency calculate karo.
        for(char c : s) {
            mp[c]++;
        }

        // Agar unique characters already k ya usse kam hain,
        // toh kisi deletion ki zarurat nahi.
        if(mp.size() <= k) {
            return 0;
        }

        vector<int> freqs;

        // Sirf frequencies store karo, characters ki zarurat nahi.
        for(auto& p : mp) {
            freqs.push_back(p.second);
        }

        // Increasing order mein sort karo taaki least frequent
        // characters ko pehle completely remove kar sakein.
        sort(freqs.begin(), freqs.end());

        // Humein exactly itne unique characters remove karne hain.
        int toremove = mp.size() - k;

        int del = 0;

        // Least frequent characters delete karna optimal hai,
        // kyunki inse minimum total deletions lagenge.
        for(int i = 0; i < toremove; i++) {
            del += freqs[i];
        }

        return del;
    }
};

// Time Complexity: O(N + U log U)
// N = length of string
// U = number of unique characters

// Space Complexity: O(U)