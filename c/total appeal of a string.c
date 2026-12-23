#include <string.h>

long long appealSum(char* s) {
    long long total_appeal = 0;
    int last_pos[26];
    
    // Initialize last seen positions of all characters to -1
    for (int i = 0; i < 26; i++) {
        last_pos[i] = -1;
    }
    
    int n = strlen(s);
    for (int i = 0; i < n; i++) {
        int c = s[i] - 'a';
        // Number of substrings where s[i] is the first occurrence of character c
        long long left_choices = i - last_pos[c];
        long long right_choices = n - i;
        
        total_appeal += left_choices * right_choices;
        last_pos[c] = i;
    }
    
    return total_appeal;
}