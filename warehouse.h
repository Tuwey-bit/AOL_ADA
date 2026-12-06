#ifndef WAREHOUSE_H
#define WAREHOUSE_H

typedef struct { 
    int id;
    char name[50];
    char address[100];

    double latitude;
    double longitude;

} Warehouse;

#endif