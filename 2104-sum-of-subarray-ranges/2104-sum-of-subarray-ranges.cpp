class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        //brute force
        long long sum = 0;
        int n = nums.size();

        for(int i = 0; i < n; i++) {

            // Har subarray ka starting element hi initial min aur max hoga.
            long long maxi = nums[i];
            long long mini = nums[i];

            for(int j = i+1; j < n; j++) {

                // Current subarray ka minimum aur maximum update karo.
                maxi = max(maxi, (long long)nums[j]);
                mini = min(mini, (long long)nums[j]);

                // Har subarray ka range = maximum - minimum.
                sum += (maxi - mini);
            }
        }

        return sum;
    }
};

// Time Complexity: O(N^2)
// Space Complexity: O(1)