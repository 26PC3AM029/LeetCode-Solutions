
#include <stdlib.h>

typedef long long ll;

typedef struct {
    ll m, b;
} Line;

ll query(Line *h, int *head, int tail, ll x) {
    while (*head < tail &&
           h[*head].m * x + h[*head].b >=
           h[*head + 1].m * x + h[*head + 1].b) {
        (*head)++;
    }

    return h[*head].m * x + h[*head].b;
}

int removeMiddle(Line a, Line b, Line c) {
    return (__int128)(b.b - a.b) * (b.m - c.m)
        >= (__int128)(c.b - b.b) * (a.m - b.m);
}

long long minimumCost(int* nums, int numsSize,
                      int* cost, int costSize, int k) {

    int n = numsSize;

    ll *p = calloc(n + 1, sizeof(ll));
    ll *q = calloc(n + 1, sizeof(ll));
    ll *dp = calloc(n + 1, sizeof(ll));
    Line *h = malloc((n + 1) * sizeof(Line));

    for (int i = 1; i <= n; i++) {
        p[i] = p[i - 1] + nums[i - 1];
        q[i] = q[i - 1] + cost[i - 1];
    }

    ll total = q[n];

    int head = 0, tail = 0;

    h[tail++] = (Line){0, 0};

    for (int i = 1; i <= n; i++) {

        ll x = p[i];

        dp[i] = x * q[i] + query(h, &head, tail - 1, x);

        Line newLine;

        newLine.m = -q[i];
        newLine.b = dp[i] + (ll)k * (total - q[i]);

        while (tail - head >= 2 &&
               removeMiddle(h[tail - 2],
                            h[tail - 1], newLine)) {
            tail--;
        }

        h[tail++] = newLine;
    }

    ll ans = dp[n] + (ll)k * total;

    free(p);
    free(q);
    free(dp);
    free(h);

    return ans;
}
