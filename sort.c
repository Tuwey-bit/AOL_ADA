#include <stdio.h>
#include "sort.h"
#include "analysis.h"

#include "../models/package.h"


double getPackageWeight(Package package) {
    return package.quantity * package.unitWeight;
}

void merge(
    int indices[],
    int temp[],
    int left,
    int middle,
    int right,
    Package packages[]
) {
    int i = left;
    int j = middle + 1;
    int k = left;

    while (i <= middle && j <= right) {
        double weightI = getPackageWeight(packages[indices[i]]);
        double weightJ = getPackageWeight(packages[indices[j]]);

        mergeSortOperations++;

        if (weightI >= weightJ) {
            temp[k++] = indices[i++];
        } else {
            temp[k++] = indices[j++];
        }
    }

    while (i <= middle) {
        temp[k++] = indices[i++];
    }
    while (j <= right) {
        temp[k++] = indices[j++];
    }
    for (i = left; i <= right; i++) {
        indices[i] = temp[i];
    }
}

void mergeSort(
    int indices[],
    int temp[],
    int left,
    int right,
    Package packages[]
) {
    if (left >= right) {
        return;
    }

    int middle = left + (right - left) / 2;

    mergeSort(indices, temp, left, middle, packages);
    mergeSort(indices, temp, middle + 1, right, packages);
    merge(indices, temp, left, middle, right, packages);
}
