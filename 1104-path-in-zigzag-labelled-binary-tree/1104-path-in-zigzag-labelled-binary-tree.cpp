
class Solution {
public:
    vector<int> pathInZigZagTree(int label) {
        vector<int> ans;

        // Har level ki starting value find karenge.
        // Level 0: 1
        // Level 1: 2
        // Level 2: 4
        // Level 3: 8 ...
        //
        // Jab tak next level ki starting value label se chhoti ya equal hai,
        // tab tak current level ko aage badhate rahenge.
        int level_min = 1;

        while(level_min * 2 <= label) {
            level_min *= 2;
        }

        // Leaf node se root tak parent calculate karte hue path banayenge.
        while(label >= 1) {

            // Current node ko path mein add karo.
            ans.push_back(label);

            // Current level ki maximum value:
            // Agar minimum = 4 hai, toh maximum = 7 hoga.
            int level_max = level_min * 2 - 1;

            // Zigzag tree mein labels alternate direction mein hote hain.
            // Isliye current label ka normal position nikalne ke liye
            // minimum + maximum - label use karte hain.
            //
            // Uske baad /2 karne se parent label mil jata hai.
            label = (level_min + level_max - label) / 2;

            // Parent previous level mein hota hai,
            // isliye next level ki minimum value half kar do.
            level_min /= 2;
        }

        // Abhi path leaf se root ki taraf hai.
        // Question mein root se leaf tak path chahiye.
        reverse(ans.begin(), ans.end());

        return ans;
    }
};
