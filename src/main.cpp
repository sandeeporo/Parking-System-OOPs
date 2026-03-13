#include <iostream>
#include <string>
#include <limits> // Required for clearing the input buffer
#include "../include/ParkingLot.hpp"
#include "../include/Vehicle.hpp"

void showMenu() {
    std::cout << "\n--- PARKING MANAGEMENT SYSTEM ---\n";
    std::cout << "1. Park a Car\n";
    std::cout << "2. Park a Motorbike\n";
    std::cout << "3. Park a Truck\n";
    std::cout << "4. Process Exit & Bill\n";
    std::cout << "5. Exit Program\n";
    std::cout << "Selection: ";
}

int main() {
    ParkingLot myLot(3, 5);
    int choice;
    std::string plate;

    while (true) {
        showMenu();
        
        // Validation: Check if input is a number
        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Please enter a number (1-5).\n";
            std::cin.clear(); // Reset the error state of cin
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Clear the buffer
            continue;
        }

        if (choice == 5) break;

        if (choice >= 1 && choice <= 3) {
            std::cout << "Enter License Plate: ";
            std::cin >> plate;
            
            Vehicle* v = nullptr;
            if (choice == 1) v = new Car(plate);
            else if (choice == 2) v = new Motorbike(plate);
            else if (choice == 3) v = new Truck(plate);

            if (!myLot.processEntry(v)) {
                delete v; 
            }
        } 
        else if (choice == 4) {
            std::cout << "Enter Plate to Exit: ";
            std::cin >> plate;
            myLot.processExit(plate);
        } else {
            std::cout << "Choice out of range. Try again.\n";
        }
    }

    std::cout << "Cleaning up memory and exiting system...\n";
    return 0;
}