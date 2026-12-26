/*
This is the first question where i learned about multi source BFS , i initially spent almost 2.5 hours trying this but failed
Then i came to know about muti source BFS and solved within 20 mins after that . 
So identifying the right approach and right preprocessing procedure in graph problems in more important(lesson i learnt😂)

TC:O(m*n)
Space : O(m*n)

The LC:733 is easier compared to this , i solved that too . It is a normal traversal with proper boundary checking 
*/
class Solution {
public:
    
    int bfs(vector<vector<int>>& grid,int m,int n){
        int minutes=-1;
        queue<pair<int,int>> q;
        
        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                if(grid[i][j]==2){
                    q.push({i,j});
                }
            }
        }
        
        while(!q.empty()){
            int qsize=q.size();
    
            for(int i=0;i<qsize;i++){
                int currR=q.front().first;
                int currC=q.front().second;
                q.pop();

                // Top
                if(currR>0){
                    if(grid[currR-1][currC]==1){
                        if(grid[currR-1][currC]==1){
                            grid[currR-1][currC]=2;
                            q.push({currR-1,currC});
                        }
                    }
                }

                // Down
                if(currR<m-1){
                    if(grid[currR+1][currC]==1){
                        if(grid[currR+1][currC]==1){
                            grid[currR+1][currC]=2;
                            q.push({currR+1,currC});
                        }
                    }
                }
                // Right[element side]
                if(currC>0){
                    if(grid[currR][currC-1]==1){
                        if(grid[currR][currC-1]==1){
                            grid[currR][currC-1]=2;
                            q.push({currR,currC-1});
                        }
                    }
                }
                // Left Side
                if(currC<n-1){
                    if(grid[currR][currC+1]==1){
                        if(grid[currR][currC+1]==1){
                            grid[currR][currC+1]=2;
                            q.push({currR,currC+1});
                        }
                    }
                }
            }
            minutes++;
        }

        bool isFreshOrangePresent=false;
        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                if(grid[i][j]==1){
                    isFreshOrangePresent=true;
                }
            }
        }
        
        if(isFreshOrangePresent){
            return -1;
        }
        if(minutes==-1) return 0;
        return minutes;
    }
    int orangesRotting(vector<vector<int>>& grid) {
        int m=grid.size();
        int n=grid[0].size();
        return bfs(grid,m,n);
    }
};