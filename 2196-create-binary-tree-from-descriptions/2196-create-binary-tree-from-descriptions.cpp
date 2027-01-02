class Solution {
public:
    TreeNode* createBinaryTree(vector<vector<int>>& descriptions) {
        unordered_map<int, TreeNode*> nodeByValue;
        unordered_set<int> childValues;
        for (const auto& description : descriptions) {
            int parentValue = description[0];
            int childValue = description[1];
            bool isLeftChild = description[2] == 1;
            if (!nodeByValue.count(parentValue)) {
                nodeByValue[parentValue] = new TreeNode(parentValue);
            }
            if (!nodeByValue.count(childValue)) {
                nodeByValue[childValue] = new TreeNode(childValue);
            }
            if (isLeftChild) {
                nodeByValue[parentValue]->left = nodeByValue[childValue];
            } else {
                nodeByValue[parentValue]->right = nodeByValue[childValue];
            }
            childValues.insert(childValue);
        }
        for (const auto& description : descriptions) {
            if (!childValues.count(description[0])) {
                return nodeByValue[description[0]];
            }
        }
        return nullptr;
    }
};