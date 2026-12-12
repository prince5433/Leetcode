class Solution {
public:
#define ll long long
    long long maxProduct(vector<int>& nums) {
        // Convert to abs values safely in long long
    ll n = nums.size();
        vector<ll> arr(nums.size());
        for(int i=0;i<n;i++){
            arr[i]=abs(nums[i]);
        }

        sort(arr.begin(), arr.end());
 

        // Product of two largest absolute values * 100000
        return arr[n - 1] * arr[n - 2] * 100000LL;
    }
};
