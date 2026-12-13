class Solution {
public:
    // 无向图判环, 并查集
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        const int nodeSize = edges.size();

        for (int i = nodeSize - 1; i >= 0; --i) {
            // cout << "i = " << i << endl;
            vector<int> parent;
            parent.reserve(nodeSize + 1);

            for (int i = 0; i <= nodeSize; ++i) {
                parent.emplace_back(i);
            }

            for (int j = 0; j < nodeSize; ++j) {
                // cout << "j = " << j << endl;
                if (i == j)
                    continue;
                if (findRoot(edges[j][0], parent) !=
                    findRoot(edges[j][1], parent)) {
                    parent[findRoot(edges[j][0], parent)] = findRoot(edges[j][1], parent);
                }

                // for (int p = 1; p <= nodeSize; ++p) {
                //     cout << parent[p] << " ";
                // }
                // cout << endl;
            }

            int pre = findRoot(parent[1], parent);

            for (int j = 2; j <= nodeSize; ++j) {
                if (findRoot(parent[j], parent) != pre)
                    break;
                if (j == nodeSize){
                // cout<<"return "<<endl;
                // for (int p = 1; p <= nodeSize; ++p) {
                //     cout << parent[p] << " ";
                // }
                // cout << endl;
                    return edges[i];
                }
            }
        }

        return {};
    }

private:
    int findRoot(int x, vector<int>& parent) {
        // cout << "find " << n << endl;
        while (parent[x] != x) {
            // cout << "parent[n] " << parent[n] << " parent[parent[n]] "
                //  << parent[parent[n]] << endl;
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }
};