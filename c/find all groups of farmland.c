/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned in *returnColumnSizes.
 */

#include <stdlib.h>

int** findFarmland(int** land, int landSize, int* landColSize,
                   int* returnSize, int** returnColumnSizes) {

    int m = landSize;
    int n = landColSize[0];

    int **ans = (int **)malloc(m * n * sizeof(int *));
    *returnColumnSizes = (int *)malloc(m * n * sizeof(int));

    *returnSize = 0;

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {

            if (land[i][j] == 1 &&
                (i == 0 || land[i - 1][j] == 0) &&
                (j == 0 || land[i][j - 1] == 0)) {

                int r2 = i;
                int c2 = j;

                while (r2 + 1 < m && land[r2 + 1][j] == 1)
                    r2++;

                while (c2 + 1 < n && land[i][c2 + 1] == 1)
                    c2++;

                ans[*returnSize] = (int *)malloc(4 * sizeof(int));

                ans[*returnSize][0] = i;
                ans[*returnSize][1] = j;
                ans[*returnSize][2] = r2;
                ans[*returnSize][3] = c2;

                (*returnColumnSizes)[*returnSize] = 4;

                (*returnSize)++;
            }
        }
    }

    return ans;
}