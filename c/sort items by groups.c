#include <stdlib.h>

int* sortItems(int n, int m, int* group, int groupSize,
               int** beforeItems, int beforeItemsSize,
               int* beforeItemsColSize, int* returnSize) {

    int G = m;

    for (int i = 0; i < n; i++) {
        if (group[i] == -1)
            group[i] = G++;
    }

    int E = 0;
    for (int i = 0; i < n; i++)
        E += beforeItemsColSize[i];

    int *gh = malloc(G * sizeof(int));
    int *gn = malloc((E + 1) * sizeof(int));
    int *gt = malloc((E + 1) * sizeof(int));
    int *gd = calloc(G, sizeof(int));

    int *ih = malloc(n * sizeof(int));
    int *in = malloc((E + 1) * sizeof(int));
    int *it = malloc((E + 1) * sizeof(int));
    int *id = calloc(n, sizeof(int));

    int *head = malloc(G * sizeof(int));
    int *next = malloc(n * sizeof(int));

    for (int i = 0; i < G; i++) {
        gh[i] = -1;
        head[i] = -1;
    }

    for (int i = 0; i < n; i++)
        ih[i] = -1;

    // Group items
    for (int i = 0; i < n; i++) {
        next[i] = head[group[i]];
        head[group[i]] = i;
    }

    int gc = 0, ic = 0;

    // Build dependency graphs
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < beforeItemsColSize[i]; j++) {
            int p = beforeItems[i][j];

            if (group[p] == group[i]) {
                it[ic] = i;
                in[ic] = ih[p];
                ih[p] = ic++;
                id[i]++;
            } else {
                gt[gc] = group[i];
                gn[gc] = gh[group[p]];
                gh[group[p]] = gc++;
                gd[group[i]]++;
            }
        }
    }

    int size = G > n ? G : n;
    int *q = malloc(size * sizeof(int));
    int *order = malloc(G * sizeof(int));
    int *ans = malloc(n * sizeof(int));

    // Sort groups
    int front = 0, rear = 0, count = 0;

    for (int i = 0; i < G; i++)
        if (gd[i] == 0)
            q[rear++] = i;

    while (front < rear) {
        int u = q[front++];
        order[count++] = u;

        for (int e = gh[u]; e != -1; e = gn[e]) {
            int v = gt[e];
            if (--gd[v] == 0)
                q[rear++] = v;
        }
    }

    if (count != G) {
        *returnSize = 0;
        free(gh); free(gn); free(gt); free(gd);
        free(ih); free(in); free(it); free(id);
        free(head); free(next); free(q); free(order);
        free(ans);
        return NULL;
    }

    // Sort items inside each group
    count = 0;

    for (int k = 0; k < G; k++) {
        int g = order[k];
        front = rear = 0;

        for (int i = head[g]; i != -1; i = next[i])
            if (id[i] == 0)
                q[rear++] = i;

        while (front < rear) {
            int u = q[front++];
            ans[count++] = u;

            for (int e = ih[u]; e != -1; e = in[e]) {
                int v = it[e];
                if (--id[v] == 0)
                    q[rear++] = v;
            }
        }
    }

    *returnSize = count;

    free(gh); free(gn); free(gt); free(gd);
    free(ih); free(in); free(it); free(id);
    free(head); free(next); free(q); free(order);

    if (count != n) {
        free(ans);
        *returnSize = 0;
        return NULL;
    }

    return ans;
}
