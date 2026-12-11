#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

bool canMakeSubsequence(char *s, char *t) {
    int n = (int)strlen(s);
    int m = (int)strlen(t);

    if (n == 0) {
        return true;
    }
    if (n > m) {
        return false;
    }

    int *leftMatch = (int *)malloc((size_t)n * sizeof(int));
    int *rightMatch = (int *)malloc((size_t)n * sizeof(int));
    if (!leftMatch || !rightMatch) {
        free(leftMatch);
        free(rightMatch);
        return false;
    }

    int tIdx = 0;
    for (int i = 0; i < n; i++) {
        while (tIdx < m && t[tIdx] != s[i]) {
            tIdx++;
        }
        if (tIdx < m) {
            leftMatch[i] = tIdx;
            tIdx++;
        } else {
            leftMatch[i] = -1;
        }
    }

    tIdx = m - 1;
    for (int i = n - 1; i >= 0; i--) {
        while (tIdx >= 0 && t[tIdx] != s[i]) {
            tIdx--;
        }
        if (tIdx >= 0) {
            rightMatch[i] = tIdx;
            tIdx--;
        } else {
            rightMatch[i] = -1;
        }
    }

    bool possible = false;
    for (int i = 0; i < n; i++) {
        int leftBound = (i == 0) ? -1 : leftMatch[i - 1];
        int rightBound = (i == n - 1) ? m : rightMatch[i + 1];

        if ((i == 0 || leftBound != -1) && (i == n - 1 || rightBound != -1)) {
            if (leftBound + 2 <= rightBound) {
                possible = true;
                break;
            }
        }
    }

    free(leftMatch);
    free(rightMatch);
    return possible;
}
