
class FreqStack {
public:

    // Priority Queue mein tuple store kar rahe hain:
    // {frequency, appearance time, value}
    //
    // Max Heap automatically:
    // 1. Highest frequency ko priority dega.
    // 2. Frequency same hone par highest appearance time ko priority dega.
    priority_queue<tuple<int,int,int>> pq;

    // Har value kitni baar push hui hai, uski current frequency.
    unordered_map<int,int> mp;

    // Har push operation ko unique timestamp dene ke liye.
    // Latest push ka timestamp sabse bada hoga.
    int app = 0;

    FreqStack() {

    }

    void push(int val) {

        // Current value ki frequency increase karo.
        mp[val]++;

        // Heap mein current frequency, timestamp aur value store karo.
        // Timestamp tie-breaker ka kaam karega.
        pq.push({mp[val], app++, val});
    }

    int pop() {

        // Heap ka top element:
        // Highest frequency wala element.
        // Frequency same hui toh most recently pushed element.
        auto [freq, app, val] = pq.top();

        // Is entry ko heap se remove karo.
        pq.pop();

        // Value pop hone ke baad uski frequency decrease karo.
        mp[val]--;

        // Removed value return karo.
        return val;
    }
};

/*
TIME COMPLEXITY:

push():
- HashMap update: O(1) average.
- Priority Queue insertion: O(log N).
Overall: O(log N).

pop():
- Priority Queue top: O(1).
- Priority Queue removal: O(log N).
- HashMap update: O(1) average.
Overall: O(log N).

SPACE COMPLEXITY: O(N)
- Priority Queue mein push operations ki entries store hoti hain.
- HashMap mein distinct values ki frequencies store hoti hain.
*/
