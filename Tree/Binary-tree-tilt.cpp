class Solution {
public:
    int totalTilt = 0;

    int subtreeSum(TreeNode* root) {
        if (root == nullptr) {
            return 0;
        }

        int leftSum = subtreeSum(root->left);
        int rightSum = subtreeSum(root->right);

        totalTilt += abs(leftSum - rightSum);

        return leftSum + rightSum + root->val;
    }

    int findTilt(TreeNode* root) {
        totalTilt = 0;
        subtreeSum(root);
        return totalTilt;
    }
};
