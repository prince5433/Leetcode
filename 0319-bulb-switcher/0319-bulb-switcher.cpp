class Solution {
public:
    int bulbSwitch(int n) {

        // Initially saare bulbs OFF hain.

        // Har bulb ko uske divisors ke according toggle kiya jata hai.
        // Example: Bulb 6 ko rounds 1, 2, 3 aur 6 mein toggle kiya jayega.

        // Normally divisors pairs mein aate hain:
        // 6 ke pairs = (1,6), (2,3)
        // Total 4 divisors, yani 4 toggles.
        // Even number of toggles ke baad bulb OFF rahega.

        // Lekin perfect square ke divisors mein ek divisor repeat hota hai.
        // Example: 9 ke divisors = 1, 3, 9
        // Yahan 3 ka pair (3,3) banega.
        // Isliye total divisors odd honge aur bulb ON rahega.

        // Hence, sirf perfect square numbered bulbs ON rahenge.

        // 1 se n tak perfect squares ki count = floor(sqrt(n)).
        return sqrt(n);
    }
};