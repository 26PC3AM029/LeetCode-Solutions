int maxVal(int a, int b) { return a > b ? a : b; }
int longestArithmetic(int* a, int n) {
    if (n <= 2) return n;
    int pre[n], suf[n], res = 3;
    pre[0] = 1; pre[1] = 2; suf[n-1] = 1; suf[n-2] = 2;
    for (int i = 2; i < n; i++) pre[i] = (a[i]-a[i-1] == a[i-1]-a[i-2]) ? pre[i-1]+1 : 2;
    for (int i = n-3; i >= 0; i--) suf[i] = (a[i+1]-a[i] == a[i+2]-a[i+1]) ? suf[i+1]+1 : 2;
    res = maxVal(res, maxVal(suf[1] + 1, pre[n-2] + 1));
    for (int i = 1; i < n - 1; i++) {
        res = maxVal(res, maxVal(pre[i-1] + 1, suf[i+1] + 1));
        if ((a[i+1] - a[i-1]) % 2 == 0) {
            int d = (a[i+1] - a[i-1]) / 2, cur = 3;
            if (i > 1 && a[i-1] - a[i-2] == d) cur += pre[i-1] - 1;
            if (i + 2 < n && a[i+2] - a[i+1] == d) cur += suf[i+1] - 1;
            res = maxVal(res, cur);
        }
    }
    return res;
}