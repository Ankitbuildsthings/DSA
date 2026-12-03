
class Solution {
public:

    vector<int> topoSort(vector<vector<int>>& graph,
                         vector<int>& indegree,
                         vector<int>& nodes) {

        queue<int> q;

        for (int node : nodes) {
            if (indegree[node] == 0) {
                q.push(node);
            }
        }

        vector<int> ans;

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            ans.push_back(node);

            for (int next : graph[node]) {
                indegree[next]--;

                if (indegree[next] == 0) {
                    q.push(next);
                }
            }
        }

        if (ans.size() != nodes.size()) {
            return {};
        }

        return ans;
    }

    vector<int> sortItems(int n, int m,
                          vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Step 1: Give every ungrouped item a unique group

        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        int totalGroups = m;

        // Step 2: Create two graphs

        vector<vector<int>> groupGraph(totalGroups);
        vector<vector<int>> itemGraph(n);

        vector<int> groupIndegree(totalGroups, 0);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupItems(totalGroups);

        for (int i = 0; i < n; i++) {
            groupItems[group[i]].push_back(i);
        }

        // Step 3: Build dependencies

        for (int i = 0; i < n; i++) {

            for (int prev : beforeItems[i]) {

                if (group[prev] == group[i]) {

                    itemGraph[prev].push_back(i);
                    itemIndegree[i]++;

                }
                else {

                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;

                }
            }
        }

        // Step 4: Topological sort of groups

        vector<int> allGroups;

        for (int i = 0; i < totalGroups; i++) {
            allGroups.push_back(i);
        }

        vector<int> sortedGroups =
            topoSort(groupGraph, groupIndegree, allGroups);

        if (sortedGroups.empty()) {
            return {};
        }

        // Step 5: Topological sort items inside each group

        vector<int> result;

        for (int g : sortedGroups) {

            vector<int> sortedItems =
                topoSort(itemGraph, itemIndegree, groupItems[g]);

            if (sortedItems.empty() && !groupItems[g].empty()) {
                return {};
            }

            for (int item : sortedItems) {
                result.push_back(item);
            }
        }

        return result;
    }
};
