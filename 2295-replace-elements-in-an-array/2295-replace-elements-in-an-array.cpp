
class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {

        int n = nums.size();

        // Map mein store karenge:
        // number -> us number ka current index in nums.
        //
        // Isse kisi bhi number ka index O(1) average time mein mil jayega.
        unordered_map<int, int> mp;

        // Step 1: Initially array ke saare elements ke indices store karo.
        for(int i = 0; i < n; i++) {
            mp[nums[i]] = i;
        }

        // Step 2: Operations ko given order mein perform karo.
        for(auto it : operations) {

            int num = it[0];       // Jis number ko replace karna hai.
            int toReplace = it[1]; // Naya number jo insert hoga.

            // Step 3: Map se current number ka index find karo.
            // Direct index mil jayega, poori array search nahi karni padegi.
            int idx = mp[num];

            // Step 4: Array mein old number ko new number se replace karo.
            nums[idx] = toReplace;

            // Step 5: Old number ki mapping delete karo,
            // kyunki ab ye number array mein present nahi hai.
            mp.erase(num);

            // Step 6: New number ka updated index store karo.
            // New number bhi same position par aaya hai.
            mp[toReplace] = idx;
        }

        // Saare operations complete hone ke baad updated array return karo.
        return nums;
    }
};

/*
TIME COMPLEXITY: O(N + K) average

N = nums.size()
K = operations.size()

1. Initial map creation: O(N).
2. Har operation mein:
   - Map lookup: O(1) average.
   - Array update: O(1).
   - Map erase: O(1) average.
   - Map insertion/update: O(1) average.

K operations: O(K).

Overall: O(N + K) average.

SPACE COMPLEXITY: O(N)

- Map mein maximum N elements ki index mapping store hoti hai.
*/
