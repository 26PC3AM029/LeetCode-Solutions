
int countPyramids(int** grid, int gridSize, int* gridColSize) {
    int m = gridSize;
    int n = gridColSize[0];
    int ans = 0;

    int dp[m][n];

    // Count normal pyramids
    for (int i = m - 1; i >= 0; i--) {
        for (int j = 0; j < n; j++) {
            dp[i][j] = 0;

            if (grid[i][j] == 1) {
                dp[i][j] = 1;

                if (i + 1 < m && j > 0 && j + 1 < n &&
                    grid[i + 1][j] == 1) {

                    int left = dp[i + 1][j - 1];
                    int right = dp[i + 1][j + 1];

                    int min = (left < right) ? left : right;

                    dp[i][j] += min;
                }

                ans += dp[i][j] - 1;
            }
        }
    }

    // Count inverse pyramids
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            dp[i][j] = 0;

            if (grid[i][j] == 1) {
                dp[i][j] = 1;

                if (i > 0 && j > 0 && j + 1 < n &&
                    grid[i - 1][j] == 1) {

                    int left = dp[i - 1][j - 1];
                    int right = dp[i - 1][j + 1];

                    int min = (left < right) ? left : right;

                    dp[i][j] += min;
                }

                ans += dp[i][j] - 1;
            }
        }
    }

    return ans;
}
