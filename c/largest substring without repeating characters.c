#include <string.h>

int lengthOfLongestSubstring(char* s) {
    int last_pos[256];
    for (int i = 0; i < 256; i++) {
        last_pos[i] = -1;
    }

    int max_len = 0;
    int left = 0;

    for (int right = 0; s[right] != '\0'; right++) {
        unsigned char c = (unsigned char)s[right];

        if (last_pos[c] >= left) {
            left = last_pos[c] + 1;
        }

        last_pos[c] = right;

        int curr_len = right - left + 1;
        if (curr_len > max_len) {
            max_len = curr_len;
        }
    }

    return max_len;
}
