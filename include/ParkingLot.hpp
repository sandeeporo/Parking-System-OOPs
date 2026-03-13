#ifndef PARKINGLOT_HPP
#define PARKINGLOT_HPP

#include <vector>
#include <map>
#include <iostream>
#include <ctime>
#include <fstream>
#include <sstream>
#include "Floor.hpp"

class ParkingLot {
private:
    std::vector<Floor*> floors; 
    std::map<std::string, std::time_t> entryTimes; 
    const std::string persistenceFile = "logs/active_parking.txt";

    void logTransaction(std::string plate, double fare) {
        std::ofstream outFile("logs/history.txt", std::ios::app);   /// Meaning in depth
        if (outFile.is_open()) {
            outFile << "Vehicle: " << plate << " | Fare Paid: $" << fare << "\n";
            outFile.close();
        }
    }

    // UPDATED: Saves Plate, Type, and Time
    void saveState() {
        std::ofstream outFile(persistenceFile);
        if (!outFile.is_open()) return;
    
        for (size_t i = 0; i < floors.size(); ++i) {
            Floor* f = floors[i];
            std::map<std::string, Vehicle*> active = f->getOccupiedSlots();
            
            // Standard iterator for maximum compatibility
            for (std::map<std::string, Vehicle*>::iterator it = active.begin(); it != active.end(); ++it) {
                std::string plate = it->first;
                Vehicle* v = it->second;
                // Write: Plate,Type,Timestamp
                outFile << plate << "," << v->getTypeStr() << "," << entryTimes[plate] << "\n";
            }
        }
        outFile.close();
    }

    // UPDATED: Recreates the specific subclass based on stored type
    void loadState() {
        std::ifstream inFile(persistenceFile);
        if (!inFile.is_open()) return;

        std::string line;
        while (std::getline(inFile, line)) {
            std::stringstream ss(line);
            std::string plate, typeStr, timeStr;
            
            if (std::getline(ss, plate, ',') && std::getline(ss, typeStr, ',') && std::getline(ss, timeStr)) {
                std::time_t entryTime = std::stoll(timeStr);
                
                Vehicle* v = nullptr;
                if (typeStr == "CAR") v = new Car(plate);
                else if (typeStr == "BIKE") v = new Motorbike(plate);
                else if (typeStr == "TRUCK") v = new Truck(plate);

                if (v) {
                    for (Floor* f : floors) {
                        ParkingSlot* spot = f->findEmptySlot();
                        if (spot != nullptr) {
                            spot->park(v);
                            entryTimes[plate] = entryTime;
                            break;
                        }
                    }
                }
            }
        }
        inFile.close();
    }

public:
    ParkingLot(int numFloors, int slotsPerFloor) {
        for (int i = 0; i < numFloors; ++i) {
            floors.push_back(new Floor(i + 1, slotsPerFloor));
        }
        loadState(); 
    }

    ~ParkingLot() {
        saveState(); 
        for (Floor* f : floors) delete f; 
        floors.clear();
        std::cout << "System closed. State saved.\n";
    }

    bool processEntry(Vehicle* v) {
        for (Floor* f : floors) {
            ParkingSlot* spot = f->findEmptySlot();
            if (spot != nullptr) {
                spot->park(v);
                entryTimes[v->getPlate()] = std::time(nullptr);
                saveState(); 
                std::cout << "SUCCESS: " << v->getPlate() << " parked.\n";
                return true;
            }
        }
        return false;
    }

    void processExit(std::string plate) {
        if (entryTimes.find(plate) == entryTimes.end()) {
            std::cout << "ERROR: Vehicle not found!\n";
            return;
        }

        Vehicle* foundVehicle = nullptr;
        for (Floor* f : floors) {
            ParkingSlot* spot = f->findSlotByPlate(plate);
            if (spot != nullptr) {
                foundVehicle = spot->unpark();
                break;
            }
        }

        if (foundVehicle != nullptr) {
            double hours = (std::difftime(std::time(nullptr), entryTimes[plate])) / 3600.0;
            if (hours < 1.0) hours = 1.0;
            
            double totalFare = hours * foundVehicle->getFareRate();
            std::cout << "\n--- EXIT RECEIPT ---\nPlate: " << plate << "\nFare: $" << totalFare << "\n";

            logTransaction(plate, totalFare);
            entryTimes.erase(plate);
            saveState(); 
            delete foundVehicle; 
        }
    }
};

#endif