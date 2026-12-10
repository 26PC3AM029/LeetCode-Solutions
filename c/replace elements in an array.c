#include <stdlib.h>

#define SIZE 1048576

typedef struct {
    int key;
    int value;
    int used;
} Entry;

Entry hashTable[SIZE];

int hash(int key) {
    return ((unsigned int)key * 2654435761u) & (SIZE - 1);
}

int find(int key) {
    int i = hash(key);

    while (hashTable[i].used != 0) {
        if (hashTable[i].used == 1 &&
            hashTable[i].key == key) {
            return hashTable[i].value;
        }
        i = (i + 1) & (SIZE - 1);
    }

    return -1;
}

void insert(int key, int value) {
    int i = hash(key);

    while (hashTable[i].used == 1) {
        i = (i + 1) & (SIZE - 1);
    }

    hashTable[i].key = key;
    hashTable[i].value = value;
    hashTable[i].used = 1;
}

void removeKey(int key) {
    int i = hash(key);

    while (hashTable[i].used != 0) {
        if (hashTable[i].used == 1 &&
            hashTable[i].key == key) {
            hashTable[i].used = 2;
            return;
        }
        i = (i + 1) & (SIZE - 1);
    }
}

int* arrayChange(int* nums, int numsSize,
                 int** operations, int operationsSize,
                 int* operationsColSize, int* returnSize) {

    for (int i = 0; i < SIZE; i++) {
        hashTable[i].used = 0;
    }

    for (int i = 0; i < numsSize; i++) {
        insert(nums[i], i);
    }

    for (int i = 0; i < operationsSize; i++) {

        int oldValue = operations[i][0];
        int newValue = operations[i][1];

        int index = find(oldValue);

        if (index != -1) {
            nums[index] = newValue;

            removeKey(oldValue);
            insert(newValue, index);
        }
    }

    *returnSize = numsSize;

    return nums;
}
