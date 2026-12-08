
class Solution {
public:
    const long long MOD = 1e9 + 7;

    // Binary Exponentiation:
    // a^b ko O(log b) time mein calculate karte hain.
    long long findPower(long long a, long long b) {

        // Base case:
        // Kisi bhi number ki power 0 = 1.
        if(b == 0) return 1;

        // Recursive call:
        // a^b = (a^(b/2)) * (a^(b/2))
        // Isliye exponent ko har call mein half kar rahe hain.
        long long half = findPower(a, b / 2);

        // Half power ka square karke modulo le lo.
        // Modulo multiplication ke baad overflow risk reduce karta hai.
        long long result = (half * half) % MOD;

        // Agar exponent odd hai, toh ek extra 'a' multiply karna padega.
        // Example: a^5 = (a^2 * a^2) * a.
        if(b % 2 == 1) {
            result = (result * a) % MOD;
        }

        return result;
    }

    int countGoodNumbers(long long n) {

        // Even indices par 5 choices hain: 0, 2, 4, 6, 8.
        // Odd indices par 4 choices hain: 2, 3, 5, 7.

        // Total even positions = (n + 1) / 2
        // Total odd positions = n / 2

        // Even positions ke combinations.
        long long a = findPower(5, (n + 1) / 2);

        // Odd positions ke combinations.
        long long b = findPower(4, n / 2);

        // Multiplication rule:
        // Total combinations = 5^(even positions) * 4^(odd positions).
        long long ans = (a * b) % MOD;

        return ans;
    }
};

/*
TIME COMPLEXITY: O(log N)

- findPower(5, ...) takes O(log N).
- findPower(4, ...) takes O(log N).
- Total: O(log N).

SPACE COMPLEXITY: O(log N)

- Recursive binary exponentiation ki call stack depth O(log N) hai.
*/
