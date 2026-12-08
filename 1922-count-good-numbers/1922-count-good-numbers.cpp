class Solution {
public:
 const long long MOD = 1e9 + 7;

    long long findPower(long long a, long long b) {
        if (b == 0) return 1;

        long long half = findPower(a, b / 2);

        long long result = (half * half) % MOD;

        if (b % 2 == 1) {
            result = (result * a) % MOD;
        }

        return result;
    }


    int countGoodNumbers(long long n) {
        if(n==1)return 5;
        long long a=findPower(5,n/2);
        long long b=findPower(4,n/2);
         long long ans= (a*b)%MOD;
       if(n&1){
       ans=(ans*5)%MOD;
       } 
       return ans;
    }
};