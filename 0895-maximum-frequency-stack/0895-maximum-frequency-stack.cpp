class FreqStack {
public:
priority_queue<tuple<int,int,int>> pq;//freq,app,val
unordered_map<int,int> mp;
int app=0;
    FreqStack() {
        
    }
    
    void push(int val) {
        mp[val]++;
        pq.push({mp[val],app++,val});
        
    }
    
    int pop() {
        auto[freq,app,val]=pq.top();
        pq.pop();
        mp[val]--;
        return val;
    }
};

/**
 * Your FreqStack object will be instantiated and called as such:
 * FreqStack* obj = new FreqStack();
 * obj->push(val);
 * int param_2 = obj->pop();
 */