#include <stdlib.h>
#include <string.h>

char* convert(char* s, int numRows) {
    int n = (int)strlen(s);
    if (numRows <= 1 || numRows >= n) {
        char* direct = (char*)malloc((size_t)n + 1);
        memcpy(direct, s, (size_t)n + 1);
        return direct;
    }

    int activeRows = numRows;
    char** rows = (char**)malloc((size_t)activeRows * sizeof(char*));
    int* lens = (int*)calloc((size_t)activeRows, sizeof(int));

    for (int r = 0; r < activeRows; r++) {
        rows[r] = (char*)malloc((size_t)n + 1);
    }

    int currRow = 0;
    int goingDown = 0;

    for (int i = 0; i < n; i++) {
        rows[currRow][lens[currRow]++] = s[i];
        if (currRow == 0 || currRow == activeRows - 1) {
            goingDown = !goingDown;
        }
        currRow += goingDown ? 1 : -1;
    }

    char* result = (char*)malloc((size_t)n + 1);
    int pos = 0;
    for (int r = 0; r < activeRows; r++) {
        memcpy(result + pos, rows[r], (size_t)lens[r]);
        pos += lens[r];
        free(rows[r]);
    }
    result[n] = '\0';

    free(rows);
    free(lens);
    return result;
}
