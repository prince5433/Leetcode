class Solution {
public:
int m,n;
vector<vector<int>> dp;
int solve(int r,int c,vector<vector<int>>& grid){
    if(r>=m || r<0 || c<0 || c>=n || grid[r][c]==0) return 0;
    if(dp[r][c]!=-1) return dp[r][c];
    int dl=solve(r+1,c-1,grid);
    int d=solve(r+1,c,grid);
    int dr=solve(r+1,c+1,grid);
    return dp[r][c]=1+min({dl,d,dr});
}
int countPyramid(vector<vector<int>>& grid){
    dp.assign(m,vector<int>(n,-1));
    int total=0;
    for(int r=0;r<m;r++){
        for(int c=0;c<n;c++){
            if(grid[r][c]==1){
                int maxHeight=solve(r,c,grid);
                total+=maxHeight-1;
            }
        }
    }
    return total;
}
    int countPyramids(vector<vector<int>>& grid) {
        m=grid.size();
        n=grid[0].size();
        int ans=countPyramid(grid);
        reverse(grid.begin(),grid.end());
        ans+=countPyramid(grid);
        return ans;
    }
};