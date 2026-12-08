
class Solution {
public:
    typedef long long ll;

    int minimumAverageDifference(vector<int>& nums) {

        ll sum = 0;

        // Step 1: Pure array ka total sum calculate karo.
        // Long long use kar rahe hain kyunki array ka total sum
        // int ki range se bada ho sakta hai.
        for(int x : nums) {
            sum += x;
        }

        ll mini = LLONG_MAX;

        ll leftsum = 0;
        ll rightsum = 0;

        ll leftavg = 0;
        ll rightavg = 0;

        ll idx = 0;
        ll n = nums.size();

        // Step 2: Har index ko partition point maan kar check karo.
        // Current index ka element left subarray ka part hoga.
        for(int i = 0; i < nums.size(); i++) {

            // Current element ko left subarray ke sum mein add karo.
            leftsum += nums[i];

            // Left average = Left sum / Left subarray size.
            // Left subarray mein total (i + 1) elements hain.
            leftavg = leftsum / (i + 1);

            // Right subarray ka sum independently calculate nahi karna.
            // Total sum mein se left sum subtract karne par
            // right subarray ka sum mil jayega.
            rightsum = sum - leftsum;

            // Agar current index last index nahi hai,
            // toh right subarray mein elements available hain.
            if(i != n - 1) {

                // Right subarray mein total (n - i - 1) elements hain.
                rightavg = rightsum / (n - i - 1);

            } 
            else {

                // Last index par right subarray empty hota hai.
                // Problem ke according empty right subarray ka average 0 hai.
                rightavg = 0;
            }

            // Dono averages ka absolute difference calculate karo.
            // Hume minimum difference find karna hai.
            ll diff = abs(leftavg - rightavg);

            // Agar current difference ab tak ke minimum se chhota hai,
            // toh minimum difference aur uska index update karo.
            if(diff < mini) {

                mini = diff;
                idx = i;
            }
        }

        // Minimum average difference wala index return karo.
        // Strictly smaller condition use karne se tie hone par
        // smallest index automatically retain hota hai.
        return idx;
    }
};

/*
TIME COMPLEXITY: O(N)

1. Total sum calculate karna: O(N).
2. Har index par left sum update: O(1).
3. Right sum, averages aur difference: O(1).
4. Complete traversal: O(N).

Overall TC = O(N).

SPACE COMPLEXITY: O(1)

- Sirf constant number of variables use ho rahe hain.
- Koi additional array ya data structure nahi banaya.

Overall SC = O(1).
*/
