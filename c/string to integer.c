#include <limits.h>
#include <stdbool.h>

int myAtoi(char *s) {
    int i = 0;
    int sign = 1;
    int result = 0;

    // 1. Ignore any leading whitespace (' ')
    while (s[i] == ' ') {
        i++;
    }

    // 2. Check for '+' or '-' sign
    if (s[i] == '-' || s[i] == '+') {
        if (s[i] == '-') {
            sign = -1;
        }
        i++;
    }

    // 3. Read digits (leading zeros are naturally handled) until a non-digit or end of string
    while (s[i] >= '0' && s[i] <= '9') {
        int digit = s[i] - '0';

        // 4. Check for 32-bit signed integer overflow before updating result
        // INT_MAX is 2147483647 (2^31 - 1), INT_MIN is -2147483648 (-2^31)
        if (result > INT_MAX / 10 || (result == INT_MAX / 10 && digit > INT_MAX % 10)) {
            return (sign == 1) ? INT_MAX : INT_MIN;
        }

        result = result * 10 + digit;
        i++;
    }

    return result * sign;
}
