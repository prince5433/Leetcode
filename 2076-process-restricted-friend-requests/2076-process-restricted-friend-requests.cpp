class Solution {
public:
vector<int> parent;
vector<int> rank;
int find(int x){
    if(parent[x]==x) return x;
    return parent[x]=find(parent[x]);
}
void Union(int a,int b){
  int a_par = find(a);
int b_par = find(b);
    if(a_par==b_par) return;
   if(rank[a_par] <= rank[b_par]){
    parent[a_par] = b_par;
    rank[b_par]++;
} else {
    parent[b_par] = a_par;
    rank[a_par]++;
}
}
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        parent.resize(n);
        rank.resize(n,0);
        for(int i=0;i<n;i++){
            parent[i]=i;
        }
        vector<bool> result;
        for(auto& request:requests){
            int u=request[0];
            int v=request[1];

            int rootU=find(u);
            int rootV=find(v);

            bool canFriend=true;

            if(rootU!=rootV){
                for(auto& restriction:restrictions){
                    int rootX=find(restriction[0]);
                    int rootY=find(restriction[1]);

                    if((rootX==rootU&& rootY==rootV) ||(rootX==rootV && rootY==rootU)){
                        canFriend=false;
                        break;
                    }
                }
            }
            if(canFriend){
                Union(u,v);
            }
            result.push_back(canFriend);
        }
        return result;
    }
};