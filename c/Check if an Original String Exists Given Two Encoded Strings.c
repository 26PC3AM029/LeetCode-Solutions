
#include <stdbool.h>
#include <string.h>

#define OFFSET 13000
#define WIDTH 26001

static signed char dp[41][41][WIDTH];

bool dfs(char *s1, char *s2, int i, int j, int diff,
         int n, int m) {

    if (i == n && j == m)
        return diff == 0;

    int d = diff + OFFSET;

    if (dp[i][j][d] != -1)
        return dp[i][j][d];

    bool ans = false;
    int num = 0;

    // Process numbers in s1
    for (int k = i; k < n && k < i + 3; k++) {
        if (s1[k] < '1' || s1[k] > '9')
            break;

        num = num * 10 + s1[k] - '0';

        if (dfs(s1, s2, k + 1, j, diff + num,
                n, m)) {
            ans = true;
            goto done;
        }
    }

    // Process numbers in s2
    num = 0;

    for (int k = j; k < m && k < j + 3; k++) {
        if (s2[k] < '1' || s2[k] > '9')
            break;

        num = num * 10 + s2[k] - '0';

        if (dfs(s1, s2, i, k + 1, diff - num,
                n, m)) {
            ans = true;
            goto done;
        }
    }

    // Match extra characters from s2
    if (diff > 0 && j < m &&
        s2[j] >= 'a' && s2[j] <= 'z') {

        if (dfs(s1, s2, i, j + 1, diff - 1,
                n, m)) {
            ans = true;
            goto done;
        }
    }

    // Match extra characters from s1
    if (diff < 0 && i < n &&
        s1[i] >= 'a' && s1[i] <= 'z') {

        if (dfs(s1, s2, i + 1, j, diff + 1,
                n, m)) {
            ans = true;
            goto done;
        }
    }

    // Match equal letters
    if (diff == 0 && i < n && j < m &&
        s1[i] == s2[j] &&
        s1[i] >= 'a' && s1[i] <= 'z') {

        if (dfs(s1, s2, i + 1, j + 1, 0,
                n, m)) {
            ans = true;
        }
    }

done:
    dp[i][j][d] = ans;
    return ans;
}

// LeetCode required function
bool possiblyEquals(char* s1, char* s2) {

    int n = strlen(s1);
    int m = strlen(s2);

    memset(dp, -1, sizeof(dp));

    return dfs(s1, s2, 0, 0, 0, n, m);
}
