class Solution {
private:
    // Helper function for Kahn's Algorithm (Topological Sort)
    vector<int> topologicalSort(vector<vector<int>>& adj, vector<int>& indegree, int totalNodes) {
        queue<int> q;
        for (int i = 0; i < totalNodes; ++i) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }
        
        vector<int> order;
        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            order.push_back(curr);
            
            for (int next : adj[curr]) {
                if (--indegree[next] == 0) {
                    q.push(next);
                }
            }
        }
        
        // If a cycle exists, return an empty list
        return order.size() == totalNodes ? order : vector<int>();
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // 1. Assign unique group IDs to ungrouped items (group[i] == -1)
        int groupId = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = groupId++;
            }
        }
        
        // 2. Build adjacency lists and in-degree arrays for both items and groups
        vector<vector<int>> itemAdj(n);
        vector<int> itemIndegree(n, 0);
        
        vector<vector<int>> groupAdj(groupId);
        vector<int> groupIndegree(groupId, 0);
        
        for (int curr = 0; curr < n; ++curr) {
            for (int prev : beforeItems[curr]) {
                // Item-level dependency
                itemAdj[prev].push_back(curr);
                itemIndegree[curr]++;
                
                // Group-level dependency (only if items belong to different groups)
                if (group[prev] != group[curr]) {
                    groupAdj[group[prev]].push_back(group[curr]);
                    groupIndegree[group[curr]]++;
                }
            }
        }
        
        // 3. Perform topological sort on both items and groups
        vector<int> itemOrder = topologicalSort(itemAdj, itemIndegree, n);
        vector<int> groupOrder = topologicalSort(groupAdj, groupIndegree, groupId);
        
        if (itemOrder.empty() || groupOrder.empty()) {
            return {};
        }
        
        // 4. Bucket sorted items into their respective groups
        vector<vector<int>> groupedItems(groupId);
        for (int item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }
        
        // 5. Combine items following the sorted group order
        vector<int> result;
        for (int grp : groupOrder) {
            for (int item : groupedItems[grp]) {
                result.push_back(item);
            }
        }
        
        return result;
    }
};