class Solution {
public:
    // 无向图判环, 并查集
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        const int nodeSize = static_cast<int>(edges.size());
        vector<int> parent(nodeSize + 1);
        for (int i = 0; i <= nodeSize; ++i) {
            parent[i] = i;
        }

        for (int i = 0; i < nodeSize; ++i) {
            int r1 = findRoot(edges[i][0], parent);
            int r2 = findRoot(edges[i][1], parent);
            if (r1 != r2) {
                parent[r1] = r2;
            } else
                return edges[i];
        }
        return {};
    }

private:
    int findRoot(int x, vector<int>& parent) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }
};