
class Solution {
public:
    vector<int> parent;
    vector<int> rank;

    // Har person ka ultimate parent find karte hain.
    // Path compression se future find operations fast ho jaate hain.
    int find(int x) {
        if(parent[x] == x) return x;

        return parent[x] = find(parent[x]);
    }

    // Do different groups ko merge karne ke liye Union operation.
    void Union(int a, int b) {
        int a_par = find(a);
        int b_par = find(b);

        // Agar dono already same group mein hain toh merge ki zarurat nahi.
        if(a_par == b_par) return;

        // Union by Rank: smaller/equal height wale tree ko
        // larger height wale tree ke neeche attach karte hain.
        if(rank[a_par] <= rank[b_par]) {
            parent[a_par] = b_par;
            rank[b_par]++;
        } 
        else {
            parent[b_par] = a_par;
            rank[a_par]++;
        }
    }

    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {

        parent.resize(n);
        rank.resize(n, 0);

        // Initially har person apne khud ke group mein hai.
        for(int i = 0; i < n; i++) {
            parent[i] = i;
        }

        vector<bool> result;

        // Har friendship request ko ek-ek karke process karenge.
        for(auto& request : requests) {
            int u = request[0];
            int v = request[1];

            // Dono persons ke current groups ke leaders find karo.
            int rootU = find(u);
            int rootV = find(v);

            bool canFriend = true;

            // Agar dono already same group mein hain,
            // toh request accept karne se koi naya merge nahi hoga.
            if(rootU != rootV) {

                // Check karo ki in dono groups ke beech
                // koi restricted pair toh nahi ban raha.
                for(auto& restriction : restrictions) {

                    int rootX = find(restriction[0]);
                    int rootY = find(restriction[1]);

                    // Restriction ke dono persons agar proposed
                    // groups mein hain, toh friendship allowed nahi hai.
                    // Dono possible arrangements check kar rahe hain.
                    if((rootX == rootU && rootY == rootV) ||
                       (rootX == rootV && rootY == rootU)) {

                        canFriend = false;
                        break;
                    }
                }
            }

            // Agar koi restriction violate nahi hui,
            // toh dono groups ko permanently merge kar do.
            if(canFriend) {
                Union(u, v);
            }

            // Har request ka result store karo.
            result.push_back(canFriend);
        }

        return result;
    }
};
