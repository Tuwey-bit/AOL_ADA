#ifndef PACKAGE_H
#define PACKAGE_H

typedef struct {
    int id;
    char productName[50];

    int warehouseId;
    int customerId;

    int quantity;
    double unitWeight;

} Package;

#endif