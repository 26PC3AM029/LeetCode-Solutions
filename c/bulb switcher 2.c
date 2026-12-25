
int flipLights(int n, int presses) {
    if (n > 6)
        n = 6;

    int seen[64] = {0};
    int count = 0;

    for (int mask = 0; mask < 16; mask++) {
        int bits = __builtin_popcount((unsigned int)mask);

        if (bits > presses || (presses - bits) % 2 != 0)
            continue;

        int state = 0;

        for (int i = 1; i <= n; i++) {
            int on = 1;

            if (mask & 1)
                on ^= 1;

            if ((mask & 2) && i % 2 == 0)
                on ^= 1;

            if ((mask & 4) && i % 2 == 1)
                on ^= 1;

            if ((mask & 8) && (i - 1) % 3 == 0)
                on ^= 1;

            if (on)
                state |= (1 << (i - 1));
        }

        if (!seen[state]) {
            seen[state] = 1;
            count++;
        }
    }

    return count;
}
