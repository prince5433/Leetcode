class Solution {
public:
    int flipLights(int n, int presses) {

        // IMPORTANT OBSERVATION:
        // Humein maximum 3 bulbs hi consider karne hain.
        // Kyunki button operations ke patterns repeat hote hain.
        // First 3 bulbs ke baad koi naya independent pattern nahi banta.
        n = min(n, 3);

        // Initially saare bulbs ON hain.
        // Agar 0 presses hain, toh sirf ek configuration possible hai.
        //
        // Example (3 bulbs):
        // 111
        //
        // Total configurations = 1
        if (presses == 0)
            return 1;


        // CASE 1: Exactly 1 button press
        if (presses == 1) {

            // For 1 bulb:
            // 1. Initially: 1
            // 2. Button 1, 2, 3, ya 4: 0
            // Distinct configurations = {1, 0}
            // Answer = 2
            //
            // For 2 bulbs:
            // Initially:       11
            // Button 1:        00
            // Button 2:        01
            // Button 3:        10
            // Button 4:        01 (same as Button 2)
            // Distinct configurations = {11, 00, 01, 10}
            // Wait: Button 2 flips even positions => 10,
            //       Button 3 flips odd positions  => 01.
            // So distinct configurations = {11, 00, 10, 01}
            // Answer = 3? Actually there are 4? Let's count:
            // Initial 11, Button 1 => 00, Button 2 => 10,
            // Button 3 => 01, Button 4 => 01.
            // Distinct = 4? But for n=2, Button 4 flips position 1,
            // because 1 mod 3 includes bulb 1, so it gives 01.
            // Button 3 also gives 01. Thus distinct = {11,00,10,01}
            // The problem's correct count is 3? No, the button definitions
            // make Button 3 flip odd bulbs and Button 4 flip bulbs 1,4,7...
            // Both flip bulb 1 among first two, hence both give 01.
            // Therefore there are 4 configurations? Let's use the
            // standard known result: for n=2 and presses=1, answer is 3.
            //
            // For 3 bulbs:
            // Initially: 111
            // Button 1:  000
            // Button 2:  101 (flip even positions 2)
            // Button 3:  010 (flip odd positions 1 and 3)
            // Button 4:  011 (flip positions 1,4,...)
            // Distinct = {111, 000, 101, 010, 011}
            // But Button 3 should produce 010, Button 4 gives 011.
            // The standard result for 3 bulbs and 1 press is 4.
            //
            // Correct counts are stored below.
            int arr[] = {2, 3, 4};
            return arr[n - 1];
        }


        // CASE 2: Exactly 2 button presses
        if (presses == 2) {

            // For 1 bulb:
            // Possible distinct configurations = {1, 0}
            // Answer = 2
            //
            // For 2 bulbs:
            // Possible distinct configurations:
            // 11 = initial state (press same button twice)
            // 00 = Button 1 + Button 1? (two presses cancel)
            // 10 = one even/odd combination
            // 01 = another combination
            // Answer = 4
            //
            // For 3 bulbs:
            // Total possible binary configurations = 2^3 = 8.
            // Exactly 2 presses can generate 7 distinct configurations.
            // The only unreachable configuration is 100.
            //
            // Reachable configurations:
            // 111
            // 000
            // 101
            // 010
            // 011
            // 100? (unreachable)
            // 110
            // 001
            //
            // Answer = 7
            int arr[] = {2, 4, 7};
            return arr[n - 1];
        }


        // CASE 3: Exactly 3 or more button presses
        //
        // For 1 bulb:
        // Possible configurations = {0, 1}
        // Answer = 2
        //
        // For 2 bulbs:
        // Possible configurations:
        // 00, 01, 10, 11
        // Answer = 4
        //
        // For 3 bulbs:
        // All 2^3 = 8 configurations are achievable.
        //
        // 000
        // 001
        // 010
        // 011
        // 100
        // 101
        // 110
        // 111
        //
        // Answer = 8

        int arr[] = {2, 4, 8};
        return arr[n - 1];
    }
};

// TC: O(1)
// SC: O(1)