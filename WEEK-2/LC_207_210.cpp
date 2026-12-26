// LC:207
/*
This is the base version of this question , i simply solved it using cycle detection method using DFS 
*/
class Solution {
public:
    bool dfs(int node,vector<vector<int>> &adj,vector<int> &visited,vector<int> &dfsVisited){
        visited[node]=1;
        dfsVisited[node]=1;

        for(int i=0;i<adj[node].size();i++){
            if(visited[adj[node][i]] == 0) {
                if(dfs(adj[node][i], adj, visited, dfsVisited)) {
                    return true;
                }
            }
            else if(visited[adj[node][i]]==1 && dfsVisited[adj[node][i]]==1){
                return true;
            }
        }
        dfsVisited[node]=0;
        return false;
    }

    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);

        for(int i=0;i<prerequisites.size();i++){
            int parent=prerequisites[i][0];
            int child=prerequisites[i][1];
            adj[parent].push_back(child);
        }

        vector<int> visited(numCourses,0);
        vector<int > dfsVisited(numCourses,0);

        for(int i=0;i<numCourses;i++){
            if(visited[i]==0){
                if(dfs(i,adj,visited,dfsVisited)){
                    return false;
                }
            }
        }
        return true;
    }
};
// LC:210
/*
This is an extended version of LC:210 , here instead of just checking whether courses crash or not , we want to return the order to study
So i solved it using totpological sort using DFS

After this i solved Course Schedule 4 , now only i started  graph and practising , so i tried , that question involves some heavy preprocessing 
after 1.5 hours i completed that .
*/
class Solution {
public:
    bool isCyclePresent(int node,vector<vector<int>>& graph,vector<int>&visited,vector<int>&dfsVisited){
        visited[node]=1;
        dfsVisited[node]=1;
        for(int adjNodes:graph[node]){
            if(visited[adjNodes]==0){
                if(isCyclePresent(adjNodes,graph,visited,dfsVisited)){
                    return true;
                }
            }
            else if(dfsVisited[adjNodes]==1){
                return true;
            }
        }
        dfsVisited[node]=0;
        return false;
    }
    void dfs(int node,vector<vector<int>>& graph,vector<int>&visited,stack<int> &order){
        visited[node]=1;
        for(int adjNodes:graph[node]){
            if(!visited[adjNodes]){
                dfs(adjNodes,graph,visited,order);
            }
        }
        order.push(node);
    }
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        // Don't confusion this with general topological sort definition . Because u and v may differ and poiting direction may differ , so don't consufe with it .
        int V=numCourses;
        vector<vector<int>>graph(V);
        for(int i=0;i<prerequisites.size();i++){
            int pointingTo=prerequisites[i][1];
            int pointedBy=prerequisites[i][0];
            graph[pointingTo].push_back(pointedBy);
        }

        // In the sample test cases provided there is no cycles , but there are some inner test cases which contains cycles , so before starting the dfs just check whether a cycle is present , if a cycle is detected the answer is always be [] , else we want to return the proper order

        vector<int> vforcycle(V,0); //visited for cycle detection
        vector<int> vforCycleDfs(V,0); //DFS visited for cycle detection 
        for(int i=0;i<V;i++){
            if(vforcycle[i]==0){
                if(isCyclePresent(i,graph,vforcycle,vforCycleDfs)){
                    return {};
                }
            }
        }

        vector<int> visited(V,0);
        stack<int> sstack;
        vector<int> orderOfStudy;

        for(int i=0;i<V;i++){
            if(!visited[i]){
                dfs(i,graph,visited,sstack);
            }
        }

        while(!sstack.empty()){
            orderOfStudy.push_back(sstack.top());
            sstack.pop();
        }
        return orderOfStudy;
    }
};

