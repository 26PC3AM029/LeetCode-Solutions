int bulbSwitch(int n) {
    int left = 0, right = n;

    while (left <= right) {
        long long mid = left + (right - left) / 2;

        if (mid * mid <= n) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return right;
}