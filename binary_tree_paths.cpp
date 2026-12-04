class Solution {
public:
    vector<string> binaryTreePaths(TreeNode* root) {
        vector<string> paths;
        if (!root) return paths;
        
        dfs(root, "", paths);
        return paths;
    }

private:
    void dfs(TreeNode* node, string currentPath, vector<string>& paths) {
        currentPath += to_string(node->val);
        
        if (!node->left && !node->right) {
            paths.push_back(currentPath);
            return;
        }
        
        if (node->left) {
            dfs(node->left, currentPath + "->", paths);
        }
        if (node->right) {
            dfs(node->right, currentPath + "->", paths);
        }
    }
};