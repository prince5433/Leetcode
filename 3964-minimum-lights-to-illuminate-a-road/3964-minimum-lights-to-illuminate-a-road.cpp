class Solution {
public:
    int minLights(vector<int>& lights) {

        int n = lights.size();

        /*
        STEP 1: Difference Array banao.

        Har existing bulb apne radius ke according
        ek continuous range illuminate karta hai.

        Agar bulb index i par hai aur radius lights[i] hai:

        Left  = max(0, i - lights[i])
        Right = min(n-1, i + lights[i])

        Difference Array se har range ko O(1) mein mark kar sakte hain.

        diff[L]++       => L se coverage start
        diff[R+1]--     => R ke baad coverage stop

        Baad mein prefix sum se actual coverage calculate karenge.
        */

        vector<int> diff(n + 1, 0);

        for (int i = 0; i < n; i++) {

            // lights[i] > 0 means index i par existing bulb hai.
            if (lights[i] > 0) {

                int left = max(0, i - lights[i]);
                int right = min(n - 1, i + lights[i]);

                // Coverage start.
                diff[left]++;

                // Coverage end.
                diff[right + 1]--;
            }
        }

        /*
        STEP 2: Prefix Sum se illuminated array banao.

        curr batata hai ki current position ko kitne existing bulbs
        illuminate kar rahe hain.

        curr > 0  => Position illuminated hai.
        curr == 0 => Position dark hai.
        */

        vector<bool> isilluminated(n, false);

        int curr = 0;

        for (int i = 0; i < n; i++) {

            curr += diff[i];

            if (curr > 0)
                isilluminated[i] = true;
        }

        /*
        STEP 3: Greedy approach se minimum new bulbs add karo.

        IMPORTANT:
        Additional bulb position j par install karne se
        positions j-1, j, j+1 illuminate hoti hain.

        Ab maan lo current leftmost dark position i hai.

        Hum new bulb ko i+1 position par install karenge.

        Isse coverage hogi:

        i, i+1, i+2

        Example:

        Index:       0  1  2  3  4
        Illuminated: F  F  F  F  F

        Leftmost dark position = 0

        New bulb position 1 par install hoga.

        Coverage:
                    0  1  2
                    T  T  T

        Ab next uncovered position index 3 hogi.

        Isliye i += 3 karenge.

        GREEDY WHY?

        Leftmost dark position i ko cover karna compulsory hai.

        Ek new bulb maximum 3 consecutive positions cover kar sakta hai.

        Agar bulb ko i+1 par place karte hain,
        toh leftmost dark position ke saath next 2 positions bhi cover
        ho jaati hain.

        Is placement se ek bulb ka maximum possible useful coverage
        milta hai, isliye minimum bulbs use hote hain.
        */

        int newbulbs = 0;

        for (int i = 0; i < n;) {

            if (!isilluminated[i]) {

                // Leftmost dark position mil gayi.
                // Usko cover karne ke liye bulb i+1 par install karo.
                newbulbs++;

                // Bulb i+1 par hai, toh i, i+1, i+2 cover honge.
                // Next unchecked position i+3 hogi.
                i += 3;
            }
            else {

                // Existing bulb already light de raha hai.
                // Is position par additional bulb ki zarurat nahi.
                i++;
            }
        }

        return newbulbs;
    }
};

/*
TIME COMPLEXITY:

1. Difference Array: O(N)
2. Prefix Sum:       O(N)
3. Greedy Traversal: O(N)

TOTAL TC = O(N)


SPACE COMPLEXITY:

1. diff array:        O(N)
2. isilluminated:     O(N)

TOTAL SC = O(N)
*/