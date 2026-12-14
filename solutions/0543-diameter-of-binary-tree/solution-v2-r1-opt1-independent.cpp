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
        int maxDiameter = 0;
        if (root == nullptr)
            return 0;
        findLongestLeaf(root, maxDiameter);
        return maxDiameter;
    }

private:
    int findLongestLeaf(TreeNode* root, int& maxDiameter) {
        int leftEdges = 0, rightEdges = 0;
        if (root->left != nullptr)
            leftEdges = 1 + findLongestLeaf(root->left, maxDiameter);

        if (root->right != nullptr)
            rightEdges = 1 + findLongestLeaf(root->right, maxDiameter);

        maxDiameter = max(maxDiameter, leftEdges + rightEdges);
        return max(leftEdges, rightEdges);
    }
};