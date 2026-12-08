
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

    int countValidStrings(int n, int k) {
        long long x = findPower(26, k);
        long long y = findPower(25, n - k);

        return (x * y) % MOD;
    }
};
