
char* resultingString(char* s) {
    int top = -1;
    int n = strlen(s);

    for (int i = 0; i < n; i++) {
        if (top >= 0) {
            int diff = abs(s[i] - s[top]);

            if (diff == 1 || diff == 25) {
                top--;
                continue;
            }
        }

        s[++top] = s[i];
    }

    s[top + 1] = '\0';

    return s;
}
