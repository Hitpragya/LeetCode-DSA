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
    TreeNode* buildTree(vector<int>& inorder, vector<int>& postorder) {
        int nodeCount = inorder.size();
        unordered_map<int, int> valueToInorderIndex;
        valueToInorderIndex.reserve(nodeCount);

        for (int index = 0; index < nodeCount; ++index) {
            valueToInorderIndex[inorder[index]] = index;
        }

        int postorderIndex = nodeCount - 1;
        return constructTree(inorder, postorder, valueToInorderIndex, postorderIndex, 0, nodeCount - 1);
    }

private:
    TreeNode* constructTree(vector<int>& inorder, vector<int>& postorder,
                            unordered_map<int, int>& valueToInorderIndex,
                            int& postorderIndex, int inorderStart, int inorderEnd) {
        if (inorderStart > inorderEnd) {
            return nullptr;
        }

        int rootValue = postorder[postorderIndex--];
        int rootInorderIndex = valueToInorderIndex[rootValue];

        TreeNode* rootNode = new TreeNode(rootValue);
        rootNode->right = constructTree(inorder, postorder, valueToInorderIndex, postorderIndex, rootInorderIndex + 1, inorderEnd);
        rootNode->left = constructTree(inorder, postorder, valueToInorderIndex, postorderIndex, inorderStart, rootInorderIndex - 1);

        return rootNode;
    }
};