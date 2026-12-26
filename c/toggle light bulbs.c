int* toggleLightBulbs(int* bulbs, int bulbsSize, int* returnSize) {
    int state[101] = {0};

    for (int i = 0; i < bulbsSize; i++) {
        state[bulbs[i]] = !state[bulbs[i]];
    }

    *returnSize = 0;

    for (int i = 1; i <= 100; i++) {
        if (state[i]) {
            (*returnSize)++;
        }
    }

    int* result = (int*)malloc((*returnSize) * sizeof(int));

    int k = 0;
    for (int i = 1; i <= 100; i++) {
        if (state[i]) {
            result[k++] = i;
        }
    }

    return result;
}