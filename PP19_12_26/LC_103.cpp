/*
I solved this using Level order traverasal using a queue and a boolean flag [vairable name : moveRight] . In this question i initally struggled with maintaing the boolean , even though the code looks quite big the operations are simple and easy to understand 
TC  : O(n) , visits each and every node once 
SC : O(w)
*/
class Solution {
public:
    vector<vector<int>> zigzagLevelOrder(TreeNode* root) {
        
        vector<vector<int>> ans;
        if(root==NULL){
            return ans;
        }
        queue<TreeNode*> q;
        q.push(root);

        bool moveRight=true;

        while(!q.empty()){
            int size=q.size();
            vector<int> temp;

            vector<TreeNode*> tempq;
            for(int i=0;i<size;i++){
                TreeNode *newNode=q.front();
                q.pop();
                tempq.push_back(newNode);
            }
            reverse(tempq.begin(),tempq.end());
            

            for(int i=0;i<size;i++){
                TreeNode *root=tempq[i];
                temp.push_back(root->val);
                
                if(moveRight){
                    if(root->left!=NULL){
                        q.push(root->left);
                    }
                    if(root->right!=NULL){
                        q.push(root->right);
                    }
                }
                else{
                    if(root->right!=NULL){
                        q.push(root->right);
                    }
                    if(root->left!=NULL){
                        q.push(root->left);
                    }
                }
                
            }
            ans.push_back(temp);
            moveRight=moveRight==true?false:true;
        }
        return ans;
    }
};