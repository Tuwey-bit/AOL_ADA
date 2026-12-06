#ifndef CUSTOMER_H
#define CUSTOMER_H

typedef struct {
    int id;
    char name[50];
    char address[100];

    double latitude;
    double longitude;

}Customer;

#endif