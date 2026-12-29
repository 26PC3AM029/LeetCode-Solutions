
#include <stdlib.h>
#include <limits.h>

long long maxProfit(int n, int** edges, int edgesSize,
                    int* edgesColSize, int* score, int scoreSize) {

    int *pre = (int*)calloc(n, sizeof(int));

    for (int i = 0; i < edgesSize; i++) {
        int u = edges[i][0];
        int v = edges[i][1];
        pre[v] |= (1 << u);
    }

    int total = 1 << n;

    long long *dp = (long long*)malloc(total * sizeof(long long));

    for (int i = 0; i < total; i++)
        dp[i] = LLONG_MIN;

    dp[0] = 0;

    for (int mask = 0; mask < total; mask++) {

        if (dp[mask] == LLONG_MIN)
            continue;

        int pos = __builtin_popcount((unsigned int)mask) + 1;

        for (int v = 0; v < n; v++) {

            if (mask & (1 << v))
                continue;

            if ((pre[v] & mask) == pre[v]) {

                int newMask = mask | (1 << v);

                long long profit =
                    dp[mask] + (long long)score[v] * pos;

                if (profit > dp[newMask])
                    dp[newMask] = profit;
            }
        }
    }

    long long ans = dp[total - 1];

    free(pre);
    free(dp);

    return ans;
}
