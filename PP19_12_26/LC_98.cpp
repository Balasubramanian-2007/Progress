/*
I almost spent 2 hours for this quesion then used AI assitance and learned this pattern , because i didnt' get the [MIN,MAX] approach on my own , so strugled for a very long time with my own approach then got frustated and asked about this , then GPT give a hint to maintain [min,max] then i got the core idea of this kind of problems , after learning this pattern i solved 2-3 more question over the period with this pattern .
The edge i faced is the same you mentioned about the INT_MIN,INT_MAX overflow so i changed it into LONG LONG and solved this question 
*/
class Solution {
public:
    bool checkBST(TreeNode* root, long long minVal, long long maxVal) {

        if (root == NULL)
            return true;

        if (root->val <= minVal || root->val >= maxVal)
            return false;

        return checkBST(root->left, minVal, root->val) && checkBST(root->right, root->val, maxVal);
    }
    bool isValidBST(TreeNode* root) {
        return checkBST(root,LLONG_MIN,LLONG_MAX);
    }
};