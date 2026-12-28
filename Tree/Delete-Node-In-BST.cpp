// iterative approach
class Solution {
public:
    TreeNode* findInOrderSuccessor(TreeNode* node) {
        TreeNode* curr = node->right;
        
        while (curr != nullptr && curr->left != nullptr) {
            curr = curr->left;
        }
        return curr;
    }

    TreeNode* deleteNode(TreeNode* root, int key) {
        if (root == nullptr) {
            return nullptr;
        }

        TreeNode* prev = nullptr;
        TreeNode* curr = root;

        while (curr != nullptr && curr->val != key) {
            prev = curr;
            if (key < curr->val) {
                curr = curr->left;
            } else {
                curr = curr->right;
            }
        }

        if (curr == nullptr) {
            return root;
        }

        if (curr->left == nullptr && curr->right == nullptr) {
            
            if (prev == nullptr) {
                delete curr;
                return nullptr;
            }

            if (prev->left == curr) {
                prev->left = nullptr;
            } else {
                prev->right = nullptr;
            }
            delete curr;
            return root;
        }

        if (curr->left == nullptr) {
            if (prev == nullptr) {
                TreeNode* newRoot = curr->right;
                delete curr;
                return newRoot;
            }
            if (prev->left == curr) {
                prev->left = curr->right;
            } else {
                prev->right = curr->right;
            }
            delete curr;
            return root;
        }

        if (curr->right == nullptr) {
            
            if (prev == nullptr) {
                TreeNode* newRoot = curr->left;
                delete curr;
                return newRoot;
            }

            if (prev->left == curr) {
                prev->left = curr->left;
            } else {
                prev->right = curr->left;
            }
            delete curr;
            return root;
        }

        TreeNode* temp = findInOrderSuccessor(curr);
        int successorVal = temp->val;
        
        curr->right = deleteNode(curr->right, successorVal);
        curr->val = successorVal;

        return root;
    }
};
