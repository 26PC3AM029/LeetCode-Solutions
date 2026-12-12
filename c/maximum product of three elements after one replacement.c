#include <limits.h>

long long maxProduct(int* nums, int numsSize) {
    long long max1 = LLONG_MIN, max2 = LLONG_MIN, max3 = LLONG_MIN;
    long long min1 = LLONG_MAX, min2 = LLONG_MAX;

    for (int i = 0; i < numsSize; i++) {
        long long val = nums[i];

        if (val >= max1) {
            max3 = max2;
            max2 = max1;
            max1 = val;
        } else if (val >= max2) {
            max3 = max2;
            max2 = val;
        } else if (val > max3) {
            max3 = val;
        }

        if (val <= min1) {
            min2 = min1;
            min1 = val;
        } else if (val < min2) {
            min2 = val;
        }
    }

    const long long LIMIT = 100000LL;

    long long p1 = max1 * max2;
    long long p2 = min1 * min2;
    long long p3 = max1 * min1;

    long long abs_p1 = p1 < 0 ? -p1 : p1;
    long long abs_p2 = p2 < 0 ? -p2 : p2;
    long long abs_p3 = p3 < 0 ? -p3 : p3;

    long long best_abs_pair = abs_p1;
    if (abs_p2 > best_abs_pair) best_abs_pair = abs_p2;
    if (abs_p3 > best_abs_pair) best_abs_pair = abs_p3;

    long long ans = LIMIT * best_abs_pair;

    long long no_replace_1 = max1 * max2 * max3;
    long long no_replace_2 = max1 * min1 * min2;

    if (no_replace_1 > ans) ans = no_replace_1;
    if (no_replace_2 > ans) ans = no_replace_2;

    return ans;
}
