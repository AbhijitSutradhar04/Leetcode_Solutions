class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> outDegree, inDegree;
        
        // Reserve space to minimize hash collisions and reallocations
        adj.reserve(pairs.size());
        outDegree.reserve(pairs.size());
        inDegree.reserve(pairs.size());

        // 1. Build the directed graph and track degrees
        for (const auto& pair : pairs) {
            int u = pair[0], v = pair[1];
            adj[u].push_back(v);
            outDegree[u]++;
            inDegree[v]++;
        }

        // 2. Find the starting node for the Eulerian Path
        // Start at a node with (outDegree - inDegree == 1), otherwise pick any node
        int startNode = pairs[0][0];
        for (const auto& [node, deg] : outDegree) {
            if (deg - inDegree[node] == 1) {
                startNode = node;
                break;
            }
        }

        // 3. Hierholzer's Algorithm (Iterative to avoid recursion stack overflow)
        vector<int> path;
        stack<int> st;
        st.push(startNode);

        while (!st.empty()) {
            int curr = st.top();
            if (!adj[curr].empty()) {
                int nextNode = adj[curr].back();
                adj[curr].pop_back();
                st.push(nextNode);
            } else {
                path.push_back(curr);
                st.pop();
            }
        }

        // 4. Reverse the post-order path and construct the final pairs
        reverse(path.begin(), path.end());
        
        vector<vector<int>> result;
        result.reserve(pairs.size());
        for (size_t i = 0; i + 1 < path.size(); ++i) {
            result.push_back({path[i], path[i + 1]});
        }

        return result;
    }
};