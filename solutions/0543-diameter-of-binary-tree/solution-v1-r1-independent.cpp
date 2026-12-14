/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left),
 * right(right) {}
 * };
 */
class Solution {
public:
    int diameterOfBinaryTree(TreeNode* root) {
        ans = 0;
        if (root == nullptr)
            return 0;
        findLongestLeaf(root);
        return ans;
    }

private:
    int ans;

    int findLongestLeaf(TreeNode* root) {
        if (root->left == nullptr && root->right == nullptr)
            return 0;
        int lfNum = 0, rtNum = 0;
        if (root->left != nullptr)
            lfNum = 1+ findLongestLeaf(root->left);
        
        if (root->right != nullptr)
            rtNum = 1+ findLongestLeaf(root->right);

        // cout << root->val << " " << lfNum + rtNum << " " << max(lfNum, rtNum)
        //      << endl;
        ans = max(ans, lfNum + rtNum);
        return max(lfNum, rtNum);
    }
};