
class Solution {
public:
    int bulbSwitch(int n) {

        // Har bulb number 'i' unhi rounds mein toggle hota hai
        // jo 'i' ke factors (divisors) hain.
        //
        // Example: Bulb 6 ke factors = 1, 2, 3, 6
        // Isliye bulb 6 total 4 times toggle hoga.
        //
        // Even number of toggles -> OFF
        // Odd number of toggles  -> ON
        //
        // Ab factors generally pairs mein aate hain:
        // Example: 12 -> (1,12), (2,6), (3,4)
        // Isliye 12 ke total factors even hain -> bulb OFF.
        //
        // BUT perfect squares mein ek factor khud ke saath
        // pair hota hai.
        // Example: 16 -> (1,16), (2,8), (4,4)
        // Yahan 4 ka partner 4 khud hai.
        // Isliye factors odd hain -> bulb ON.
        //
        // Hence, sirf perfect-square positions wale bulbs ON rahenge:
        // 1, 4, 9, 16, 25, 36...
        //
        // sqrt(n) batata hai ki n tak kitne perfect squares hain.
        // Example: n = 30 -> sqrt(30) = 5.47
        // Integer part = 5 -> 1, 4, 9, 16, 25.
        //
        // TC: O(1) -> No loops or simulations.
        // SC: O(1) -> No extra data structures.

        return sqrt(n);
    }
};
