
class Solution {
public:
    int minimumBuckets(string hamsters) {

        int i = 0;
        int cnt = 0;
        int n = hamsters.size();

        while(i < n) {

            // Agar current position par hamster hai,
            // toh uske left ya right mein bucket honi zaroori hai.
            if(hamsters[i] == 'H') {

                // CASE 1:
                // Right side mein empty space available hai.
                // Bucket right side mein rakhna greedy choice hai,
                // kyunki ye current hamster ke saath next hamster ko
                // bhi serve kar sakti hai.
                if(i + 1 < n && hamsters[i + 1] == '.') {

                    cnt++;

                    // Example: H . H
                    // Middle mein bucket rakhne se dono hamsters serve ho jayenge.
                    // Isliye next 3 positions skip kar sakte hain.
                    i += 3;
                }

                // CASE 2:
                // Right side available nahi hai,
                // lekin left side mein empty space hai.
                // Toh left side mein bucket already place kar sakte hain.
                else if(i - 1 >= 0 && hamsters[i - 1] == '.') {

                    cnt++;

                    // Current hamster handle ho gaya.
                    // Aage next position se check karenge.
                    i++;
                }

                // CASE 3:
                // Na left mein space hai, na right mein.
                // Is hamster ko feed karne ke liye bucket place
                // karna impossible hai.
                else {
                    return -1;
                }
            }

            // Current position empty hai, toh simply aage badho.
            else {
                i++;
            }
        }

        return cnt;
    }
};

/*
TIME COMPLEXITY: O(N)
- Har iteration mein i either 1 ya 3 se increase hota hai.
- Isliye har character maximum ek baar process hota hai.

SPACE COMPLEXITY: O(1)
- Sirf i, cnt aur n variables use kiye hain.
- Koi extra data structure nahi banaya.
*/
