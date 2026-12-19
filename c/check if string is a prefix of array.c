
#include <stdbool.h>
#include <string.h>

bool isPrefixString(char* s, char** words, int wordsSize) {
    int i, j = 0;
    int len = strlen(s);

    for (i = 0; i < wordsSize; i++) {
        int k = 0;

        while (words[i][k] != '\0') {
            if (j >= len || s[j] != words[i][k]) {
                return false;
            }
            j++;
            k++;
        }

        if (j == len) {
            return true;
        }
    }

    return false;
}
