class Solution {
public:
typedef long long ll;
    int minimumAverageDifference(vector<int>& nums) {
        ll sum=0;
        for(int x:nums){
            sum+=x;
        }
        ll mini=LLONG_MAX;
        ll leftsum=0;
        ll rightsum=0;
        ll leftavg=0;
        ll rightavg=0;
        ll idx=0;
        ll n=nums.size();
        for(int i=0;i<nums.size();i++){
            leftsum+=nums[i];
            leftavg=leftsum/(i+1);

            rightsum=sum-leftsum;
           if(i!=n-1){
             rightavg=rightsum/(n-i-1);
           } else rightavg=0;

            ll diff=abs(leftavg-rightavg);
            if(diff<mini){
                mini=diff;
                idx=i;
            }
            
        }
        return idx;
    }
};