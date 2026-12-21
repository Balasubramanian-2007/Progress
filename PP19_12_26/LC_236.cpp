// I don't find much difficulty while solving this sir ,I didn't encountered complex edge cases
// Time complexity : O(n) , n->no_of_nodes
// Space Complexity : O(log n) avg case , O(n) worst case for skewed binary trees

// Why postorder traversal means , my brain first thinks of it instatnly because here we're towards up , if i want to check for a ancestor the best way is to move from down to up , checking the root intermediate is not necessary so  i used postorder instead of preorder
class Solution {
public:
    bool postOrder(TreeNode *root,int pv,int qv,vector<TreeNode*> &nodes){
        if(root==NULL){
            return false;
        }
        bool left=postOrder(root->left,pv,qv,nodes);
        bool right=postOrder(root->right,pv,qv,nodes);

        if(left && right){
            nodes.push_back(root);
            return true;
        }
        if(left||right){
            if(root->val==pv || root->val==qv){
                nodes.push_back(root);
            }
            return true;
        }
        if(root->val==pv or root->val==qv){
            nodes.push_back(root);
            return true;
        }
        return false;
    }
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        int pv=p->val;
        int qv=q->val;
        vector<TreeNode*> nodes;
        postOrder(root,pv,qv,nodes);
        
        if((nodes[0]->val==pv && nodes[1]->val==qv) || (nodes[0]->val==qv || nodes[1]->val==pv)){
            if(nodes.size()<=2){
                return nodes[1];
            }
            else{
                return nodes[2];
            }
        }
        return NULL;
    }
};