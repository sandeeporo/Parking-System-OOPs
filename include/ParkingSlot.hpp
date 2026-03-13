#ifndef PARKINGSLOT_HPP
#define PARKINGSLOT_HPP

#include "Vehicle.hpp"

class ParkingSlot {
private:
    int slotId;
    bool isOccupied;
    Vehicle* parkedVehicle;

public:
    ParkingSlot(int id) : slotId(id), isOccupied(false), parkedVehicle(nullptr) {}

    bool isEmpty() const { return !isOccupied; }

    void park(Vehicle* v) {
        parkedVehicle = v;
        isOccupied = true;
    }

    Vehicle* getParkedVehicle() const { 
        return parkedVehicle; 
    }

    Vehicle* unpark() {
        Vehicle* temp = parkedVehicle;
        parkedVehicle = nullptr;
        isOccupied = false;
        return temp;
    }

    int getSlotId() const { return slotId; }
};

#endif