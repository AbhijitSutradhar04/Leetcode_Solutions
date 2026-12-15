class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = land.size();
        int n = land[0].size();
        vector<vector<int>> ans;

        for (int r1 = 0; r1 < m; ++r1) {
            for (int c1 = 0; c1 < n; ++c1) {
                if (land[r1][c1] == 1) {
                    int r2 = r1;
                    int c2 = c1;

                    // Find the bottom-most row of the rectangle
                    while (r2 + 1 < m && land[r2 + 1][c1] == 1) {
                        ++r2;
                    }

                    // Find the right-most column of the rectangle
                    while (c2 + 1 < n && land[r1][c2 + 1] == 1) {
                        ++c2;
                    }

                    // Mark all cells in this farmland group as visited (0)
                    for (int i = r1; i <= r2; ++i) {
                        for (int j = c1; j <= c2; ++j) {
                            land[i][j] = 0;
                        }
                    }

                    ans.push_back({r1, c1, r2, c2});
                }
            }
        }

        return ans;
    }
};