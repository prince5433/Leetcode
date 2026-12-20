class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();

        // ==========================================
        // 1. NGE (Next Greater or Equal Element)
        // ==========================================
        vector<int> nge(n);
        stack<int> st1; // Indexes store karega
        nge[n - 1] = n; // Last element ke right mein koi nahi hai, toh boundary = n
        st1.push(n - 1);

        for (int i = n - 2; i >= 0; i--) {
            // Strictly chote elements pop karo ('<' duplicates handle karne ke liye)
            while (!st1.empty() && nums[st1.top()] < nums[i]) {
                st1.pop();
            }
            // Agar stack khali hai toh right mein koi bada/barabar nahi -> n daal do
            if (st1.size() == 0) nge[i] = n;
            else nge[i] = st1.top(); // Warna top wala index hi right boundary hai
            st1.push(i);
        }

        // ==========================================
        // 2. PGE (Previous Greater Element)
        // ==========================================
        vector<int> pge(n);
        stack<int> st2;
        pge[0] = -1; // First element ke left mein koi nahi hai, toh boundary = -1
        st2.push(0);

        for (int i = 1; i < n; i++) {
            // Chote ya barabar elements pop karo ('<=' taaki strictly greater bache)
            while (!st2.empty() && nums[st2.top()] <= nums[i]) {
                st2.pop();
            }
            // Agar stack khali hai toh left mein koi bada nahi -> -1 daal do
            if (st2.size() == 0) pge[i] = -1;
            else pge[i] = st2.top(); // Warna top wala index hi left boundary hai
            st2.push(i);
        }

        // ==========================================
        // 3. NSE (Next Smaller or Equal Element)
        // ==========================================
        vector<int> nse(n);
        stack<int> st3;
        nse[n - 1] = n; // Last element ke right mein koi nahi -> boundary = n
        st3.push(n - 1);

        for (int i = n - 2; i >= 0; i--) {
            // Strictly bade elements pop karo ('>' duplicates handle karne ke liye)
            while (!st3.empty() && nums[st3.top()] > nums[i]) {
                st3.pop();
            }
            // Agar stack khali hai toh right mein koi chota/barabar nahi -> n daal do
            if (st3.size() == 0) nse[i] = n;
            else nse[i] = st3.top();
            st3.push(i);
        }

        // ==========================================
        // 4. PSE (Previous Smaller Element)
        // ==========================================
        vector<int> pse(n);
        stack<int> st4;
        pse[0] = -1; // First element ke left mein koi nahi -> boundary = -1
        st4.push(0);

        for (int i = 1; i < n; i++) {
            // FIX: Yahan st2.top() ki jagah st4.top() aayega!
            // Bade ya barabar elements pop karo ('>=' taaki strictly smaller bache)
            while (!st4.empty() && nums[st4.top()] >= nums[i]) {
                st4.pop();
            }
            // Agar stack khali hai toh left mein koi chota nahi -> -1 daal do
            if (st4.size() == 0) pse[i] = -1;
            else pse[i] = st4.top();
            st4.push(i);
        }

        // ==========================================
        // 5. Final Contribution Calculation
        // ==========================================
        long long smmax = 0; // Sabhi subarrays ke maximums ka sum
        long long smmin = 0; // Sabhi subarrays ke minimums ka sum

        for (int i = 0; i < n; i++) {
            // nums[i] kitne subarrays ka MAXIMUM banega
            long long leftmax = i - pge[i];
            long long rightmax = nge[i] - i;
            smmax += (long long)nums[i] * leftmax * rightmax;

            // nums[i] kitne subarrays ka MINIMUM banega
            long long leftmin = i - pse[i];
            long long rightmin = nse[i] - i;
            smmin += (long long)nums[i] * leftmin * rightmin;
        }

        // Total Range Sum = Sum(max) - Sum(min)
        return smmax - smmin;
    }
};

// Time Complexity: O(N)
// Space Complexity: O(N)
