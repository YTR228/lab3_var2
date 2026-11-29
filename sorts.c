#include <stdio.h>
#include <stdlib.h>
#include "sorts.h"

void insertion_sort(int *array, int len){
    for (int i = 1; i < len; i++){
        int j = i - 1;
        while(j >= 0 && array[j] > array[j + 1]){
            int temp = array[j];
            array[j] = array[j + 1];
            array[j + 1] = temp;
            j--;
        }
    }

}

void merge(int *array, int left, int mid, int right) {
    int it1 = 0;
    int it2 =0;
    int *result = malloc((right - left) * sizeof(int));
    if (result == NULL) {
        printf("Не хватило памяти.\n");
        return;
    }

    while (left + it1 < mid && mid + it2 < right) {
        if (array[left + it1] < array[mid + it2]) {
            result[it1 + it2] = array[left + it1];
            it1++;
        } else {
            result[it1 + it2] = array[mid + it2];
            it2++;
        }
    }
    while (left + it1 < mid) {
        result[it1 + it2] = array[left + it1];
        it1++;
    }
    while (mid + it2 < right) {
        result[it1 + it2] = array[mid + it2];
        it2++;
    }
    for (int i = 0; i < it1 + it2; i++) {
        array[left + i] = result[i];
    }
    free(result);
}

void merge_sort(int *array, int len) {
    for (int i = 1; i < len; i *= 2) {
        for (int j = 0; j < len - i; j += 2 * i) {
            merge(array, j, j + i, (j + 2 * i < len) ? j + 2 * i : len);
        }
    }
}