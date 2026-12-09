
#include <stdbool.h>
#include <string.h>

bool matchReplacement(char* s, char* sub, char** mappings, int mappingsSize, int* mappingsColSize) {
    bool allowed[128][128] = {false};

    for (int i = 0; i < mappingsSize; i++) {
        char old = mappings[i][0];
        char new = mappings[i][1];

        allowed[(int)old][(int)new] = true;
    }

    int n = strlen(s);
    int m = strlen(sub);

    for (int i = 0; i <= n - m; i++) {
        int j;

        for (j = 0; j < m; j++) {
            if (s[i + j] != sub[j] &&
                !allowed[(int)sub[j]][(int)s[i + j]]) {
                break;
            }
        }

        if (j == m) {
            return true;
        }
    }

    return false;
}
