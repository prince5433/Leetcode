
class Solution {
public:
    vector<int> findDisappearedNumbers(vector<int>& nums) {
        int n = nums.size();
        int i = 0;

        // Cyclic Sort: Har number ko uski correct index par place karenge.
        // Number x ki correct index = x - 1 honi chahiye.
        while(i < n) {

            // Current number ko jis index par hona chahiye, woh find karo.
            int correctIdx = nums[i] - 1;

            // Agar current number already correct position par hai,
            // ya uski correct position par same number pada hai,
            // toh swap karne ka koi fayda nahi. Aage badho.
            if(nums[correctIdx] == nums[i]) {
                i++;
            }
            else {
                // Current number ko uski correct position par bhej do.
                // Jo number wahan tha, woh automatically current index par aa jayega.
                swap(nums[i], nums[correctIdx]);
            }
        }

        vector<int> ans;

        // Sorting ke baad index i par number i+1 hona chahiye.
        // Agar aisa nahi hai, toh i+1 array se missing hai.
        for(int i = 0; i < n; i++) {
            if(nums[i] != i + 1) {
                ans.push_back(i + 1);
            }
        }

        return ans;
    }
};
