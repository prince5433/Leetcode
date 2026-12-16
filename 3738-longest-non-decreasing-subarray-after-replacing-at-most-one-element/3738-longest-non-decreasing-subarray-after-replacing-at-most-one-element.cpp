
class Solution {
public:
    int longestSubarray(vector<int>& nums) {

        int n = nums.size();

        // Agar array mein ek hi element hai,
        // toh us element ko replace karne ki zarurat nahi.
        if(n <= 1) return n;

        // STEP 1: LEFT ARRAY
        // left[i] = longest non-decreasing subarray ki length
        // jo index i par END hoti hai.
        //
        // Example:
        // nums = [1, 2, 3, 1, 2]
        // left = [1, 2, 3, 1, 2]
        //
        // Matlab index 2 par end hone wali longest
        // non-decreasing subarray [1,2,3] hai, length = 3.

        vector<int> left(n, 1);

        for(int i = 1; i < n; i++) {

            // Agar current element previous element se >= hai,
            // toh previous valid subarray ko extend kar sakte hain.
            if(nums[i] >= nums[i-1]) {
                left[i] = left[i-1] + 1;
            }
            else {
                // Non-decreasing property break ho gayi.
                // Current element se new subarray start hogi.
                left[i] = 1;
            }
        }

        // STEP 2: RIGHT ARRAY
        // right[i] = longest non-decreasing subarray ki length
        // jo index i se START hoti hai.
        //
        // Is baar right se left traverse karenge,
        // taaki next elements ke basis par length calculate ho.

        vector<int> right(n, 1);

        for(int i = n-2; i >= 0; i--) {

            // Agar current element next element se <= hai,
            // toh right side ki valid subarray extend ho sakti hai.
            if(nums[i] <= nums[i+1]) {
                right[i] = right[i+1] + 1;
            }
            else {
                // Order break ho gaya, toh length 1 rahegi.
                right[i] = 1;
            }
        }

        // STEP 3: Initially koi replacement nahi karte.
        // Already existing longest non-decreasing subarray
        // ko answer mein consider karna zaroori hai.
        int ans = *max_element(left.begin(), left.end());

        // STEP 4: Har index i ko replace karne ki possibility check karo.
        for(int i = 0; i < n; i++) {

            // CASE 1:
            // nums[i] ko replace karke left side ke saath
            // non-decreasing subarray extend kar sakte hain.
            //
            // left[i-1] elements already valid hain.
            // Current replaced element bhi include hoga,
            // isliye +1.
            //
            // Agar i == 0 hai, toh left side exist nahi karti.
            int len1 = (i > 0) ? left[i-1] + 1 : 1;


            // CASE 2:
            // nums[i] ko replace karke right side ke saath
            // non-decreasing subarray extend kar sakte hain.
            //
            // right[i+1] elements valid hain.
            // Replaced current element ko include karne ke liye +1.
            //
            // Agar i last index hai, toh right side exist nahi karti.
            int len2 = (i < n-1) ? right[i+1] + 1 : 1;


            // CASE 3:
            // Sabse important case!
            //
            // Current element replace karke LEFT aur RIGHT
            // dono valid subarrays ko merge karne ki koshish karenge.
            //
            // Example:
            // [1, 2, 7, 4, 5, 6]
            //
            // 7 ko 3 se replace kar sakte hain:
            // [1, 2, 3, 4, 5, 6]
            //
            // Left aur right dono sides merge ho gayi.

            int len3 = 1;

            // Merge tabhi possible hai jab:
            // 1. Left side exist karti ho.
            // 2. Right side exist karti ho.
            // 3. nums[i-1] <= nums[i+1] ho.
            //
            // Ye condition isliye hai kyunki replaced value
            // nums[i-1] aur nums[i+1] ke beech choose kar sakte hain.
            if(i > 0 && i < n-1 && nums[i+1] >= nums[i-1]) {

                // Left valid subarray
                // + 1 replaced element
                // + Right valid subarray.
                len3 = left[i-1] + 1 + right[i+1];
            }

            // Teeno possibilities mein se maximum answer update karo.
            ans = max({ans, len1, len2, len3});
        }

        return ans;
    }
};

/*
TIME COMPLEXITY: O(N)

1. Left array construction: O(N).
2. Right array construction: O(N).
3. Initial maximum: O(N).
4. Every index replacement check: O(N).

Overall TC = O(N).

SPACE COMPLEXITY: O(N)

- Left array: O(N).
- Right array: O(N).
- Other variables: O(1).

Overall SC = O(N).
*/
