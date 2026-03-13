#ifndef VEHICLE_HPP
#define VEHICLE_HPP

#include <string>

enum class VehicleType { MOTORBIKE, CAR, TRUCK };

class Vehicle {
protected:
    std::string licensePlate;
    VehicleType type;

public:
    // Corrected initialization list
    Vehicle(std::string plate, VehicleType t) : licensePlate(plate), type(t) {}
    
    virtual ~Vehicle() {} 

    virtual double getFareRate() const = 0; 
    
    std::string getPlate() const { return licensePlate; }
    VehicleType getType() const { return type; }

    std::string getTypeStr() const {
        switch (type) {
            case VehicleType::MOTORBIKE: return "BIKE";
            case VehicleType::CAR:       return "CAR";
            case VehicleType::TRUCK:     return "TRUCK";
            default:                     return "UNKNOWN";
        }
    }
};

class Motorbike : public Vehicle {
public:
    Motorbike(std::string plate) : Vehicle(plate, VehicleType::MOTORBIKE) {}
    double getFareRate() const override { return 10.0; }
};

class Car : public Vehicle {
public:
    Car(std::string plate) : Vehicle(plate, VehicleType::CAR) {}
    double getFareRate() const override { return 20.0; }
};

class Truck : public Vehicle {
public:
    Truck(std::string plate) : Vehicle(plate, VehicleType::TRUCK) {}
    double getFareRate() const override { return 50.0; }
};

#endif