//approach 1
class Solution {
public:
    TreeNode* FindInorderSuccessor(TreeNode* node)
    {
        TreeNode* curr = node->right;
        while (curr && curr->left)
        {
            curr = curr->left;
        }
        return curr;
    }

    TreeNode* deleteNode(TreeNode* root, int key)
    {
        if (root == nullptr)
        {
            return nullptr;
        }

        if (key < root->val)
        {
            root->left = deleteNode(root->left, key);
            return root;
        }
        else if (key > root->val)
        {
            root->right = deleteNode(root->right, key);
            return root;
        }

        if (root->left == nullptr)
        {
            return root->right;
        }

        if (root->right == nullptr)
        {
            return root->left;
        }

        TreeNode* succ = FindInorderSuccessor(root);
        root->val = succ->val;
        root->right = deleteNode(root->right, succ->val);
        return root;
    }

    TreeNode* InorderTraversal(TreeNode* root, int low, int high)
    {
        if (root == nullptr)
        {
            return nullptr;
        }

        root->left = InorderTraversal(root->left, low, high);
        root->right = InorderTraversal(root->right, low, high);

        if (root->val > high || root->val < low)
        {
            root = deleteNode(root, root->val);
        }

        return root;
    }

    TreeNode* trimBST(TreeNode* root, int low, int high)
    {
        return InorderTraversal(root, low, high);
    }
};

// approach 2:
class Solution {
public:
    TreeNode* trimBST(TreeNode* root, int low, int high) {
        if (root == nullptr) {
            return nullptr;
        }

        if (root->val < low) {
            return trimBST(root->right, low, high);
        }

        if (root->val > high) {
            return trimBST(root->left, low, high);
        }

        root->left = trimBST(root->left, low, high);
        root->right = trimBST(root->right, low, high);
        return root;
    }
};
