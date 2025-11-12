#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <cctype>

using namespace std;

// --- NEW Customer Class ---
// Stores details for the rental receipt
class Customer {
private:
    string name;
    string phone;
    string cnic; // National ID Card, a good "personal detail"

public:
    // Default constructor
    Customer() : name(""), phone(""), cnic("") {}

    // Method to get details from the user
    void getDetails() {
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear buffer before getline
        cout << "Enter Customer Name: ";
        getline(cin, name);
        
        cout << "Enter Customer Phone (e.g., 0300-1234567): ";
        getline(cin, phone);
        
        cout << "Enter Customer CNIC (e.g., 12345-6789012-3): ";
        getline(cin, cnic);
    }

    // Method to display customer details on the receipt
    void display() const {
        cout << "  Customer: " << name << endl;
        cout << "  Phone: " << phone << endl;
        cout << "  CNIC: " << cnic << endl;
    }

    string getName() const { return name; }
};

// --- MODIFIED Vehicle Class ---
class Vehicle {
private: // All data is private for good encapsulation
    string brand;
    string color;
    double mileage;
    double rentPerDay;
    bool isRented; // <-- ADDED: To track status

public:
    // Constructor initializes all fields, including isRented
    Vehicle(string b, string c, double m, double r)
        : brand(b), color(c), mileage(m), rentPerDay(r), isRented(false) {}

    // --- "Getter" methods to access private data ---
    string getBrand() const { return brand; }
    double getRentPerDay() const { return rentPerDay; }
    bool getIsRented() const { return isRented; }
    
    // --- "Setter" methods to change the state ---
    void rent() { isRented = true; }
    void makeAvailable() { isRented = false; }

    virtual void displayInfo() const {
        cout << "  Brand: " << brand << endl;
        cout << "  Color: " << color << endl;
        cout << "  Mileage: " << mileage << " km/l" << endl;
        cout << "  Rent per day: $" << rentPerDay << endl;
    }

    double calculateRent(int days, double damageCost = 0) const {
        return (rentPerDay * days) + damageCost;
    }

    virtual string getType() const = 0;
};

// --- Derived classes (No changes needed) ---
class Car : public Vehicle {
public:
    Car(string b, string c, double m, double r)
        : Vehicle(b, c, m, r) {}
    string getType() const override { return "Car"; }
};

class Bike : public Vehicle {
public:
    Bike(string b, string c, double m, double r)
        : Vehicle(b, c, m, r) {}
    string getType() const override { return "Bike"; }
};

// --- NEW Rental Class ---
// This class links a Customer to a Vehicle
class Rental {
public:
    Customer customer;
    Vehicle* vehicle; // Pointer to the vehicle
    int days;
    double initialCost;

    Rental(Customer c, Vehicle* v, int d, double cost)
        : customer(c), vehicle(v), days(d), initialCost(cost) {}
};

// --- Utility function for safe number input ---
template <typename T>
T getNumericInput(const string& prompt) {
    T value;
    cout << prompt;
    while (!(cin >> value) || value < 0) {
        cout << "Invalid input. Please enter a positive number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return value;
}

// --- NEW handleRental function ---
void handleRental(vector<Car>& cars, vector<Bike>& bikes, vector<Rental>& activeRentals) {
    int choice;
    cout << "\n--- Vehicle Rental ---\n";
    cout << "1. Rent a Car\n";
    cout << "2. Rent a Bike\n";
    cout << "Enter your choice: ";
    
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cout << "Invalid input. Please enter 1 or 2: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    Vehicle* selectedVehicle = nullptr;
    int vehicleIndex = -1;

    if (choice == 1) {
        cout << "\nAvailable Cars:\n";
        int availableCount = 0;
        for (int i = 0; i < cars.size(); ++i) {
            if (!cars[i].getIsRented()) { // Only show available cars
                cout << i + 1 << ". " << cars[i].getBrand() << " ($" << cars[i].getRentPerDay() << "/day)" << endl;
                availableCount++;
            }
        }
        if (availableCount == 0) {
            cout << "Sorry, no cars are available for rent.\n";
            return;
        }

        cout << "Select a car: ";
        while (!(cin >> vehicleIndex) || vehicleIndex < 1 || vehicleIndex > cars.size() || cars[vehicleIndex - 1].getIsRented()) {
            cout << "Invalid choice or car is already rented. Please select from the available list: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        selectedVehicle = &cars[vehicleIndex - 1]; // Point to the car in the vector
    } 
    else { // choice == 2
        cout << "\nAvailable Bikes:\n";
        int availableCount = 0;
        for (int i = 0; i < bikes.size(); ++i) {
            if (!bikes[i].getIsRented()) { // Only show available bikes
                cout << i + 1 << ". " << bikes[i].getBrand() << " ($" << bikes[i].getRentPerDay() << "/day)" << endl;
                availableCount++;
            }
        }
        if (availableCount == 0) {
            cout << "Sorry, no bikes are available for rent.\n";
            return;
        }

        cout << "Select a bike: ";
        while (!(cin >> vehicleIndex) || vehicleIndex < 1 || vehicleIndex > bikes.size() || bikes[vehicleIndex - 1].getIsRented()) {
            cout << "Invalid choice or bike is already rented. Please select from the available list: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        selectedVehicle = &bikes[vehicleIndex - 1]; // Point to the bike in the vector
    }

    // Get Customer Details
    Customer newCustomer;
    newCustomer.getDetails();

    // Get Rental Duration
    int days = getNumericInput<int>("\nEnter number of days for rent: ");

    // Calculate initial cost (no damage yet)
    double initialCost = selectedVehicle->calculateRent(days);

    // --- Print the Receipt ---
    cout << "\n--- RENTAL RECEIPT ---\n";
    cout << "--- Customer Details ---\n";
    newCustomer.display();
    cout << "--- Vehicle Details ---\n";
    selectedVehicle->displayInfo();
    cout << "------------------------\n";
    cout << "  Duration: " << days << " days" << endl;
    cout << "  TOTAL RENT DUE: $" << initialCost << endl;
    cout << "------------------------\n";

    // Update system state
    selectedVehicle->rent(); // Mark the vehicle as rented
    activeRentals.push_back(Rental(newCustomer, selectedVehicle, days, initialCost)); // Add to active rentals
    
    cout << "\nVehicle rented successfully!\n";
}

// --- NEW handleReturn function ---
void handleReturn(vector<Rental>& activeRentals) {
    cout << "\n--- Vehicle Return ---\n";
    if (activeRentals.empty()) {
        cout << "There are no vehicles currently rented out.\n";
        return;
    }

    cout << "Select a rental to return:\n";
    for (int i = 0; i < activeRentals.size(); ++i) {
        cout << i + 1 << ". " << activeRentals[i].customer.getName() << " - " 
             << activeRentals[i].vehicle->getBrand() << endl;
    }

    int returnChoice = getNumericInput<int>("Enter choice: ");
    while (returnChoice < 1 || returnChoice > activeRentals.size()) {
        returnChoice = getNumericInput<int>("Invalid. Enter choice (1-" + to_string(activeRentals.size()) + "): ");
    }

    int rentalIndex = returnChoice - 1;
    Rental& rentalToReturn = activeRentals[rentalIndex];

    cout << "\n--- Returning Vehicle ---";
    cout << "\n  Rented by: " << rentalToReturn.customer.getName();
    cout << "\n  Vehicle: " << rentalToReturn.vehicle->getBrand();
    cout << "\n  Initial Cost Was: $" << rentalToReturn.initialCost;
    
    // --- LOGICAL PLACE TO ASK FOR DAMAGES ---
    double damageCost = getNumericInput<double>("\nEnter damage cost (if any, else 0): $");

    double finalTotal = rentalToReturn.initialCost + damageCost;

    // --- Print Final Bill ---
    cout << "\n--- FINAL BILL ---\n";
    cout << "  Initial Rent: $" << rentalToReturn.initialCost << endl;
    cout << "  Damages: $" << damageCost << endl;
    cout << "  ----------------\n";
    cout << "  TOTAL CHARGED: $" << finalTotal << endl;
    cout << "--------------------\n";

    // Update system state
    rentalToReturn.vehicle->makeAvailable(); // Mark vehicle as available
    activeRentals.erase(activeRentals.begin() + rentalIndex); // Remove from active rentals

    cout << "Vehicle returned successfully. Thank you!\n";
}

// --- MODIFIED main function ---
int main() {
    // Vehicles are created ONCE in main and persist
    vector<Car> cars = {
        Car("Toyota Corolla", "White", 16.5, 55),
        Car("Honda Civic", "Black", 15.0, 60),
        Car("Suzuki Alto", "Red", 18.0, 40)
    };

    vector<Bike> bikes = {
        Bike("Yamaha YBR", "Blue", 40, 25),
        Bike("Honda CD 70", "Black", 50, 20),
        Bike("Suzuki GS 150", "Red", 38, 30)
    };

    // This vector will store all active rentals
    vector<Rental> activeRentals;

    int choice;
    do {
        cout << "\n========== RENT-A-VEHICLE MAIN MENU ==========\n";
        cout << "1. Rent a Vehicle\n";
        cout << "2. Return a Vehicle\n";
        cout << "3. Exit System\n";
        cout << "================================================\n";
        
        choice = getNumericInput<int>("Enter your choice (1-3): ");

        switch (choice) {
            case 1:
                handleRental(cars, bikes, activeRentals);
                break;
            case 2:
                handleReturn(activeRentals);
                break;
            case 3:
                cout << "Thank you for using the Rent-A-Vehicle System!\n";
                break;
            default:
                cout << "Invalid choice. Please enter 1, 2, or 3.\n";
                break;
        }

    } while (choice != 3);

    return 0;
}