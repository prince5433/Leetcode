/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
vector<TreeNode*> solve(int n){
    if(n%2==0) return {};
    if(n==1){
        TreeNode* node=new TreeNode(0);
        return {node};
    }
            vector<TreeNode*> result;
    for(int i=1;i<n;i+=2){
        vector<TreeNode*> leftFbt=solve(i);
        vector<TreeNode*> rightFbt=solve(n-i-1);


        for(auto& l:leftFbt){
            for(auto& r:rightFbt){
                TreeNode* root=new TreeNode(0);
                root->left=l;
                root->right=r;
                result.push_back(root);
            }
        }
    }
    return result;
}
    vector<TreeNode*> allPossibleFBT(int n) {
        return solve(n);
    }
};