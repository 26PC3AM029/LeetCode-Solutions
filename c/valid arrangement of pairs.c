
#include <stdlib.h>

int cmp(const void *a, const void *b) {
    int x = *(const int*)a;
    int y = *(const int*)b;
    return (x > y) - (x < y);
}

int find(int *a, int n, int x) {
    int l = 0, r = n - 1;

    while (l <= r) {
        int mid = l + (r - l) / 2;

        if (a[mid] == x) return mid;
        if (a[mid] < x) l = mid + 1;
        else r = mid - 1;
    }

    return -1;
}

int** validArrangement(int** pairs, int pairsSize,
                       int* pairsColSize, int* returnSize,
                       int** returnColumnSizes) {

    int n = pairsSize;

    int *vals = malloc(2 * n * sizeof(int));

    for (int i = 0; i < n; i++) {
        vals[2*i] = pairs[i][0];
        vals[2*i+1] = pairs[i][1];
    }

    qsort(vals, 2*n, sizeof(int), cmp);

    int m = 0;

    for (int i = 0; i < 2*n; i++) {
        if (i == 0 || vals[i] != vals[i-1])
            vals[m++] = vals[i];
    }

    int *head = malloc(m * sizeof(int));
    int *to = malloc(n * sizeof(int));
    int *next = malloc(n * sizeof(int));
    int *in = calloc(m, sizeof(int));
    int *out = calloc(m, sizeof(int));

    for (int i = 0; i < m; i++)
        head[i] = -1;

    for (int i = 0; i < n; i++) {
        int u = find(vals, m, pairs[i][0]);
        int v = find(vals, m, pairs[i][1]);

        to[i] = v;
        next[i] = head[u];
        head[u] = i;

        out[u]++;
        in[v]++;
    }

    int start = find(vals, m, pairs[0][0]);

    for (int i = 0; i < m; i++) {
        if (out[i] - in[i] == 1) {
            start = i;
            break;
        }
    }

    int *stack = malloc((n+1) * sizeof(int));
    int *path = malloc((n+1) * sizeof(int));

    int top = 0, count = 0;
    stack[top++] = start;

    while (top > 0) {
        int u = stack[top-1];

        if (head[u] != -1) {
            int e = head[u];
            head[u] = next[e];
            stack[top++] = to[e];
        } else {
            path[count++] = stack[--top];
        }
    }

    int **ans = malloc(n * sizeof(int*));
    *returnColumnSizes = malloc(n * sizeof(int));
    *returnSize = n;

    for (int i = 0; i < n; i++) {
        ans[i] = malloc(2 * sizeof(int));

        ans[i][0] = vals[path[n-i]];
        ans[i][1] = vals[path[n-i-1]];

        (*returnColumnSizes)[i] = 2;
    }

    free(vals);
    free(head);
    free(to);
    free(next);
    free(in);
    free(out);
    free(stack);
    free(path);

    return ans;
}
