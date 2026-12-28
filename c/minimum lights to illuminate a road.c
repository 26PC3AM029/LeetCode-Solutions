#include <stdlib.h>

int minLights(int* lights, int lightsSize) {
    int n = lightsSize;
    int *diff = (int *)calloc(n + 1, sizeof(int));
    int *covered = (int *)calloc(n, sizeof(int));

    for (int i = 0; i < n; i++) {
        if (lights[i] > 0) {
            int l = (i - lights[i] < 0) ? 0 : i - lights[i];
            int r = (i + lights[i] >= n) ? n - 1 : i + lights[i];

            diff[l]++;
            diff[r + 1]--;
        }
    }

    int active = 0;

    for (int i = 0; i < n; i++) {
        active += diff[i];
        covered[i] = (active > 0);
    }

    int ans = 0;

    for (int i = 0; i < n; i++) {
        if (!covered[i]) {
            ans++;

            int j = (i + 1 < n) ? i + 1 : i;

            for (int k = j - 1; k <= j + 1; k++) {
                if (k >= 0 && k < n) {
                    covered[k] = 1;
                }
            }
        }
    }

    free(diff);
    free(covered);

    return ans;
}