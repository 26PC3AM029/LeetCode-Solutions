
long long subArrayRanges(int* nums, int numsSize) {
    int n = numsSize;
    int *stack = (int*)malloc(n * sizeof(int));
    int *left = (int*)malloc(n * sizeof(int));
    int *right = (int*)malloc(n * sizeof(int));

    long long maxSum = 0, minSum = 0;
    int top;

    // Sum of subarray maximums
    top = 0;
    for (int i = 0; i < n; i++) {
        while (top > 0 && nums[stack[top - 1]] <= nums[i])
            top--;

        left[i] = (top > 0) ? i - stack[top - 1] : i + 1;
        stack[top++] = i;
    }

    top = 0;
    for (int i = n - 1; i >= 0; i--) {
        while (top > 0 && nums[stack[top - 1]] < nums[i])
            top--;

        right[i] = (top > 0) ? stack[top - 1] - i : n - i;
        stack[top++] = i;
    }

    for (int i = 0; i < n; i++)
        maxSum += (long long)nums[i] * left[i] * right[i];

    // Sum of subarray minimums
    top = 0;
    for (int i = 0; i < n; i++) {
        while (top > 0 && nums[stack[top - 1]] >= nums[i])
            top--;

        left[i] = (top > 0) ? i - stack[top - 1] : i + 1;
        stack[top++] = i;
    }

    top = 0;
    for (int i = n - 1; i >= 0; i--) {
        while (top > 0 && nums[stack[top - 1]] > nums[i])
            top--;

        right[i] = (top > 0) ? stack[top - 1] - i : n - i;
        stack[top++] = i;
    }

    for (int i = 0; i < n; i++)
        minSum += (long long)nums[i] * left[i] * right[i];

    free(stack);
    free(left);
    free(right);

    return maxSum - minSum;
}
