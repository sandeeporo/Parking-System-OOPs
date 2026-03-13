#ifndef FLOOR_HPP
#define FLOOR_HPP

#include <vector>
#include <string>
#include <map>
#include "ParkingSlot.hpp"

class Floor {
private:
    int floorNumber;
    std::vector<ParkingSlot> slots; 

public:
    Floor(int fNum, int numSlots) : floorNumber(fNum) {
        for (int i = 0; i < numSlots; ++i) {
            slots.push_back(ParkingSlot(i + 100)); // Need Improvement we can give id like fNum*100+i
        }
    }

    ParkingSlot* findEmptySlot() {
        for (auto& slot : slots) {
            if (slot.isEmpty()) return &slot;
        }
        return nullptr;
    }

    ParkingSlot* findSlotByPlate(std::string plate) {
        for (auto& slot : slots) {
            if (!slot.isEmpty() && slot.getParkedVehicle()->getPlate() == plate) {
                return &slot;
            }
        }
        return nullptr;
    }

    std::map<std::string, Vehicle*> getOccupiedSlots() {
        std::map<std::string, Vehicle*> occupied;
        for (auto& slot : slots) {
            if (!slot.isEmpty()) {
                occupied[slot.getParkedVehicle()->getPlate()] = slot.getParkedVehicle();
            }
        }
        return occupied;
    }

    int getFloorNumber() const { return floorNumber; }
};

#endif