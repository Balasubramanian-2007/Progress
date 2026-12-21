/*
The reason i choosed postorder traversal is , I know that if i want to get the maximum distance  , certainly i want to take the root and left ->right . The path that passes throught the root must be the lenghtiest one , that is why i choosed postOrder
Sir if my explanation is not enough please let me know  , because i solved the question , but i don't know whether i am conveying my thought process/approach to other properly 

// Time complexity : O(n) , n->no_of_nodes
// Space Complexity : O(log n) avg case , O(n) worst case for skewed binary trees
*/


class Solution {
public:
    int height(TreeNode *root,int &diameter){
        if(root==NULL) return 0;
        int left=height(root->left,diameter);
        int right=height(root->right,diameter);
        diameter=max(diameter,left+right);
        return 1+max(left,right);
    }

    int diameterOfBinaryTree(TreeNode* root) {
        int diameter=0;
        int ans=height(root,diameter);
        return diameter;
    }
};