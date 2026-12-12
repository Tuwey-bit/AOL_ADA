#ifndef VEHICLE_H
#define VEHICLE_H

typedef struct {
    int id;
    char name[50];
    // char model[50];
    // char license_plate[20];

    double capacity;
    double AvrgSpeed;

    double costPerKm;
    double costPerHour;

    int isAvailable;

} Vehicle;

#endif