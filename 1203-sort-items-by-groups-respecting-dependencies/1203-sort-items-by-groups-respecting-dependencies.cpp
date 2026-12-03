
class Solution {
public:

//had to revisit intersting problem it is

    // KAHN'S ALGORITHM: Topological Sorting using BFS.
    //
    // adj = Directed graph
    // indegree[i] = Number of incoming edges for node i.
    //
    // Intuition:
    // Jis node ki indegree 0 hai, uski koi pending dependency nahi hai.
    // Isliye use safely process kar sakte hain.
    // Jab kisi node ko process karte hain, uske neighbours ki indegree
    // decrease kar dete hain. Jiski indegree 0 ho jaaye, use queue mein daalo.

    vector<int> topoSort(unordered_map<int, vector<int>>& adj,
                         vector<int>& indegree) {

        queue<int> que;

        // STEP 1: Saare nodes find karo jinki indegree 0 hai.
        // Ye nodes initially process hone ke liye ready hain.
        //
        // Important: Humne graph banate waqt har node ko adj mein insert kiya hai,
        // isliye adj.size() total vertices ki count represent karta hai.
        for(int i = 0; i < adj.size(); i++) {
            if(indegree[i] == 0) {
                que.push(i);
            }
        }

        vector<int> result;

        // STEP 2: BFS perform karo.
        while(!que.empty()) {

            int u = que.front();
            que.pop();

            // Current node ki saari dependencies satisfy ho chuki hain.
            // Isliye ise topological order mein add kar sakte hain.
            result.push_back(u);

            // Current node se connected saare neighbours process karo.
            for(int& v : adj[u]) {

                // u process ho gaya, toh v ki ek dependency complete ho gayi.
                indegree[v]--;

                // Agar v ki saari dependencies complete ho gayi hain,
                // toh ab v bhi process hone ke liye ready hai.
                if(indegree[v] == 0) {
                    que.push(v);
                }
            }
        }

        // Agar saare vertices process ho gaye, toh valid topological order hai.
        //
        // Agar kuch nodes process nahi hue, toh graph mein cycle hai.
        // Cycle hone par valid topological ordering possible nahi hai.
        return result.size() == adj.size() ? result : vector<int>();
    }


    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // STEP 1: Assign a unique group to every ungrouped item.
        //
        // group[i] == -1 ka matlab item kisi group mein assigned nahi hai.
        // Har aise item ko ek separate new group denge.
        //
        // Why?
        // Kyunki final answer mein items ko groups ke according arrange karna hai.
        // Ungrouped items ko bhi individual groups treat karna padega.
        for(int i = 0; i < n; i++) {
            if(group[i] == -1) {
                group[i] = m++;
            }
        }


        // STEP 2: ITEM GRAPH create karo.
        //
        // Item graph individual item dependencies represent karta hai.
        //
        // beforeItems[i] = jin items ko item i se pehle aana chahiye.
        //
        // Agar item 2, item 5 se pehle aana chahiye:
        // Edge: 2 -> 5
        //
        // itemGraph[u] = u ke baad kaunse items process ho sakte hain.
        // itemIndegree[v] = item v ki kitni dependencies pending hain.

        unordered_map<int, vector<int>> itemGraph;
        vector<int> itemIndegree(n, 0);

        // Har item ko graph mein initialize karo,
        // chahe uski koi incoming ya outgoing edge na ho.
        for(int i = 0; i < n; i++) {
            itemGraph[i] = vector<int>();
        }


        // STEP 3: GROUP GRAPH create karo.
        //
        // Group graph different groups ke beech dependencies represent karta hai.
        //
        // Example:
        // Agar group 1 ka koi item, group 2 ke item se pehle aana chahiye,
        // toh group 1 ko group 2 se pehle process karna padega.
        //
        // Edge: group 1 -> group 2
        //
        // groupGraph[u] = group u ke baad kaunse groups process ho sakte hain.
        // groupIndegree[v] = group v ki kitni dependencies pending hain.

        unordered_map<int, vector<int>> groupGraph;
        vector<int> groupIndegree(m, 0);

        // Har group ko graph mein initialize karo,
        // including groups jinke beech koi dependency nahi hai.
        for(int i = 0; i < m; i++) {
            groupGraph[i] = vector<int>();
        }


        // STEP 4: Dono graphs ki edges aur indegree fill karo.
        //
        // Har dependency ko dono levels par analyze karenge:
        //
        // A. Item dependency:
        //    prev item, current item se pehle aana chahiye.
        //
        // B. Group dependency:
        //    Agar dono items different groups mein hain,
        //    toh previous item's group bhi current item's group se pehle aayega.

        for(int i = 0; i < n; i++) {

            // beforeItems[i] mein woh saare items hain
            // jinhe item i se pehle aana zaroori hai.
            for(int prev : beforeItems[i]) {

                // A. ITEM GRAPH EDGE:
                // prev -> i
                //
                // Isse individual items ka required order maintain hoga.
                itemGraph[prev].push_back(i);
                itemIndegree[i]++;

                // B. GROUP GRAPH EDGE:
                // Group dependency tabhi banegi jab dono items
                // different groups se belong karte hon.
                //
                // Same group hone par group-level dependency ki zarurat nahi,
                // kyunki unka order item graph already handle karega.
                if(group[i] != group[prev]) {

                    int prevItemGroup = group[prev];
                    int currItemGroup = group[i];

                    // Previous item's group ko current item's group se pehle rakho.
                    groupGraph[prevItemGroup].push_back(currItemGroup);
                    groupIndegree[currItemGroup]++;
                }
            }
        }


        // STEP 5: Dono graphs ki Topological Sorting karo.
        //
        // Pehle item graph ka topological order:
        // Isse individual items ki dependencies satisfy hongi.
        //
        // Phir group graph ka topological order:
        // Isse different groups ki dependencies satisfy hongi.

        vector<int> itemOrder = topoSort(itemGraph, itemIndegree);

        vector<int> groupOrder = topoSort(groupGraph, groupIndegree);


        // Agar kisi bhi graph mein cycle hai,
        // toh valid ordering possible nahi hai.
        //
        // Example:
        // A -> B -> C -> A
        // Koi bhi node initially indegree 0 nahi hogi.
        if(itemOrder.empty() || groupOrder.empty()) {
            return vector<int>();
        }


        // STEP 6: Item order ko groups mein distribute karo.
        //
        // Map:
        // group ID -> us group ke items in topological order.
        //
        // Important intuition:
        // itemOrder already ek valid topological ordering hai.
        // Jab hum is order ko group-wise filter karenge,
        // toh same group ke items ka relative order preserve rahega.

        unordered_map<int, vector<int>> groupToItemsInOrder;

        for(int item : itemOrder) {

            int itemGroup = group[item];

            // Current item ko uske group ke andar add karo.
            groupToItemsInOrder[itemGroup].push_back(item);
        }


        // STEP 7: Final answer construct karo.
        //
        // Group graph ka topological order batata hai ki groups kis order mein aayenge.
        //
        // Har group ke andar already itemOrder ke according
        // valid item ordering available hai.
        //
        // Isliye:
        // 1. Groups ko groupOrder ke according process karo.
        // 2. Har group ke saare internally sorted items append karo.
        //
        // Isse group ordering aur item dependencies dono satisfy hongi.

        vector<int> result;

        for(int group : groupOrder) {

            // Current group ke saare items final answer mein append karo.
            result.insert(result.end(),
                          groupToItemsInOrder[group].begin(),
                          groupToItemsInOrder[group].end());
        }

        return result;
    }
};


/*
========================================================
TIME COMPLEXITY ANALYSIS
========================================================

Let:
N = Number of items
M = Total number of groups after assigning new groups
E = Total number of item dependencies (sum of beforeItems sizes)

1. Assigning new groups:
   O(N)

2. Initializing item and group graphs:
   O(N + M)

3. Building both graphs:
   O(E)
   Every dependency is processed once.
   One item edge is added, and at most one group edge is added.

4. Topological sorting:
   Item graph: O(N + E)
   Group graph: O(M + E)

   Group graph can contain duplicate edges when multiple item
   dependencies create the same group dependency.
   They are also counted and processed correctly by Kahn's algorithm.

5. Distributing items into groups:
   O(N)

6. Constructing final answer:
   O(N)

OVERALL TIME COMPLEXITY:
O(N + M + E)

Since M <= N + initial M, this is also commonly
written as O(N + M_initial + E).

Assuming average O(1) unordered_map operations.


========================================================
SPACE COMPLEXITY ANALYSIS
========================================================

1. Item graph:
   O(N + E)

2. Group graph:
   O(M + E)

3. Indegree arrays:
   O(N + M)

4. Topological order vectors and queues:
   O(N + M)

5. groupToItemsInOrder:
   O(N)

6. Final result:
   O(N)

OVERALL AUXILIARY SPACE:
O(N + M + E)

No recursion is used; both topological sorts use BFS.
*/
