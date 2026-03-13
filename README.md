# OOP-Based Multi-Floor Parking System

A professional-grade C++ simulation of a parking management system built to demonstrate advanced Object-Oriented Programming (OOP) concepts and manual memory management.

## 🚀 Key Features
- **Dynamic Vehicle Allocation:** Automatically finds the nearest available slot across multiple floors.
- **Time-Based Billing:** Uses the `<chrono>` and `<ctime>` libraries to calculate fees based on vehicle-specific rates.
- **Persistence Logging:** Saves every transaction (Plate and Fare) to `logs/history.txt`.
- **Memory Safety:** Implements virtual destructors and a robust cleanup system to ensure zero memory leaks.

## 🛠️ Technical Implementation
- **Polymorphism:** A base `Vehicle` class provides a contract for specialized `Car`, `Motorbike`, and `Truck` subclasses.
- **STL Containers:** - `std::vector` manages the physical structure (Floors/Slots).
  - `std::map` enables $O(\log n)$ lookup for vehicle entry times.
- **Manual Memory Management:** Demonstrates heap allocation (`new`/`delete`) and ownership logic within the `ParkingLot` manager.

## 📂 Project Structure
- `/include`: Header files (`.hpp`) containing class declarations.
- `/src`: Source files (`.cpp`) for logic implementation.
- `/logs`: Persistent storage for transaction history.

## ⚙️ How to Run
1. Ensure you have a C++ compiler and `make` installed.
2. Run `make` to compile.
3. Run `./parking_app` to start the simulation.