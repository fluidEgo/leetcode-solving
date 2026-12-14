class Solution {
public:
    int numIslands(vector<vector<char>>& grid) {
        if (grid.empty()) return 0;

        int R = static_cast<int>(grid.size());
        int C = static_cast<int>(grid[0].size());
        vector<uint8_t> visited(R * C, 0);
        int islands = 0;

        auto dfs = [&](auto&& self, int r, int c) -> void {
            if (r < 0 || r >= R || c < 0 || c >= C) return;
            if (grid[r][c] == '0' || visited[r * C + c] == 1) return;

            visited[r * C + c] = 1;
            self(self, r - 1, c);
            self(self, r + 1, c);
            self(self, r, c - 1);
            self(self, r, c + 1);
        };

        for (int r = 0; r < R; ++r) {
            for (int c = 0; c < C; ++c) {
                if (grid[r][c] == '1' && visited[r * C + c] == 0) {
                    ++islands;
                    dfs(dfs, r, c);
                }
            }
        }
        return islands;
    }
};