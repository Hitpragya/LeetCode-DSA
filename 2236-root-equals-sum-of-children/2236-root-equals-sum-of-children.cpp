class Solution {
public:
    bool checkTree(TreeNode* root) {
        int leftValue = root->left->val;
        int rightValue = root->right->val;
        return root->val == leftValue + rightValue;
    }
};