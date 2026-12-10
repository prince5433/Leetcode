class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        int n=nums.size();
        unordered_map<int,int> mp;
        for(int i=0;i<n;i++){
            mp[nums[i]]=i;
        }
        for(auto it:operations){
            int num=it[0];//1
            int toReplace=it[1];//3
            int idx=mp[num];//0
            nums[idx]=toReplace;//3
            mp.erase(num);
            mp[toReplace]=idx;

        }
        return nums;
    }
};