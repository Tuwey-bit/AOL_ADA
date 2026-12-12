#ifndef SORT_H
#define SORT_H

#include "../models/package.h"

double getPackageWeight(Package package);

void merge(
    int indices[],
    int temp[],
    int left,
    int middle,
    int right,
    Package packages[]
);

void mergeSort(
    int indices[],
    int temp[],
    int left,
    int right,
    Package packages[]
);

#endif
