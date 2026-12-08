
int minimumAverageDifference(int* nums, int numsSize) {
    long long total = 0;
    long long prefix = 0;
    long long minDiff = LLONG_MAX;
    int result = 0;

    for (int i = 0; i < numsSize; i++) {
        total += nums[i];
    }

    for (int i = 0; i < numsSize; i++) {
        prefix += nums[i];

        long long leftAvg = prefix / (i + 1);

        long long rightAvg = 0;

        if (i != numsSize - 1) {
            rightAvg = (total - prefix) / (numsSize - i - 1);
        }

        long long diff = leftAvg - rightAvg;

        if (diff < 0) {
            diff = -diff;
        }

        if (diff < minDiff) {
            minDiff = diff;
            result = i;
        }
    }

    return result;
}

