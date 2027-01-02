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
    int longestUnivaluePath(TreeNode* root) {
        longestPath = 0;
        longestDownward(root);
        return longestPath;
    }

private:
    int longestPath;

    int longestDownward(TreeNode* node) {
        if (node == nullptr) return 0;
        int leftChain = longestDownward(node->left);
        int rightChain = longestDownward(node->right);
        int leftExtension = 0;
        int rightExtension = 0;
        if (node->left != nullptr && node->left->val == node->val) {
            leftExtension = leftChain + 1;
        }
        if (node->right != nullptr && node->right->val == node->val) {
            rightExtension = rightChain + 1;
        }
        longestPath = max(longestPath, leftExtension + rightExtension);
        return max(leftExtension, rightExtension);
    }
};