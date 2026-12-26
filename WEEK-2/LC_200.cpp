/*
This is an easy question , a normal DFS traversal , this doesn't even feel like a graph question , it is kind of normal backtracking . 
I didn't fighted with edge cases here . The problem description is clear and staright forward.
But initially it took some time to recognise the 2D matrix .
TC:O(V+E) [Regular DFS time complexity]
SC: m and n variables which occupies O(1) , i don't used any other additional storages(variables) . The recursion stack space as this is a DFS
*/
class Solution {
public:
    void dfs(int r,int c,int m,int n,vector<vector<char>>& grid){
        if(r>=m||r<0||c>=n||c<0){
            return ;
        }
        if(grid[r][c]=='0'){
            return;
        }
        grid[r][c]='0';
        dfs(r-1,c,m,n,grid);
        dfs(r,c+1,m,n,grid);
        dfs(r,c-1,m,n,grid);
        dfs(r+1,c,m,n,grid);
    }
    int numIslands(vector<vector<char>>& grid) {
        int no_of_islands=0;
        int m=grid.size();
        int n=grid[0].size();


        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                if(grid[i][j]=='1'){
                    dfs(i,j,m,n,grid);
                    no_of_islands++;
                }
            }
        }
        return no_of_islands;
    }
};