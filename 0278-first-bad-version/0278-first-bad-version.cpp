// The API isBadVersion is defined for you.
// bool isBadVersion(int version);

class Solution {
public:
    int firstBadVersion(int n) {
        int lo = 1, hi = n;
        int ans = n; // Potential first bad version store karenge.

        while (lo <= hi) {

            // Mid calculate kiya to avoid integer overflow.
            int mid = lo + (hi - lo) / 2;

            if (isBadVersion(mid)) {

                // Mid bad hai, toh ye potential answer ho sakta hai.
                ans = mid;

                // First bad version mid ke left mein bhi ho sakta hai.
                hi = mid - 1;
            }
            else {

                // Mid good hai, toh first bad version right side mein hoga.
                lo = mid + 1;
            }
        }

        // Sabse pehla bad version return karenge.
        return ans;
    }
};

// TC: O(log N)
// SC: O(1)