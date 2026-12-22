#include <stdlib.h>

// Comparator function for qsort (ascending order)
int cmp(const void* a, const void* b) {
    return (*(int*)a - *(int*)b);
}

int minDeletion(char* s, int k) {
    if (k >= 26) return 0;

    int cnt[26] = {0};

    // 1. Count the frequency of each lowercase character
    for (int i = 0; s[i] != '\0'; i++) {
        cnt[s[i] - 'a']++;
    }

    // 2. Sort frequencies in ascending order
    qsort(cnt, 26, sizeof(int), cmp);

    // 3. Delete all occurrences of the (26 - k) least frequent characters
    int deletions = 0;
    for (int i = 0; i < 26 - k; i++) {
        deletions += cnt[i];
    }

    return deletions;
}