#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

// -------------------- BASE CLASS --------------------
class Person {
protected:
    string name;
    string phone;

public:
    void getPersonDetails() {
        cout << "Enter Name: ";
        cin >> name;
        cout << "Enter Phone: ";
        cin >> phone;
    }

    void showPersonDetails() {
        cout << "Name: " << name << endl;
        cout << "Phone: " << phone << endl;
    }
};

// -------------------- CUSTOMER CLASS --------------------
class Customer : public Person {
private:
    int customerID;

public:
    void addCustomer() {
        cout << "Enter Customer ID: ";
        cin >> customerID;
        getPersonDetails();
    }

    void showCustomer() {
        cout << "\nCustomer ID: " << customerID << endl;
        showPersonDetails();
    }

    int getID() { return customerID; }

    void saveToFile() {
        ofstream file("customers.txt", ios::app);
        file << customerID << " " << name << " " << phone << endl;
        file.close();
    }
};

// -------------------- VEHICLE CLASS --------------------
class Vehicle {
private:
    string vehicleNumber;
    string model;

public:
    void addVehicle() {
        cout << "Enter Vehicle Number: ";
        cin >> vehicleNumber;
        cout << "Enter Model: ";
        cin >> model;
    }

    void showVehicle() {
        cout << "Vehicle Number: " << vehicleNumber << endl;
        cout << "Model: " << model << endl;
    }
};

// -------------------- SERVICE CLASS --------------------
class Service {
private:
    int customerID;
    string serviceType;
    string status;

public:
    void bookService() {
        cout << "Enter Customer ID: ";
        cin >> customerID;
        cout << "Enter Service Type: ";
        cin >> serviceType;
        status = "Pending";
    }

    void updateStatus() {
        cout << "Update Status (Pending/InProgress/Completed): ";
        cin >> status;
    }

    void showService() {
        cout << "\nCustomer ID: " << customerID << endl;
        cout << "Service: " << serviceType << endl;
        cout << "Status: " << status << endl;
    }

    int getCustomerID() { return customerID; }

    void saveToFile() {
        ofstream file("services.txt", ios::app);
        file << customerID << " " << serviceType << " " << status << endl;
        file.close();
    }
};

// -------------------- BILLING (POLYMORPHISM) --------------------
class Bill {
public:
    virtual void generateBill() {
        cout << "Basic Bill Generated\n";
    }
};

class DetailedBill : public Bill {
public:
    void generateBill() {
        int cost;
        cout << "Enter Service Cost: ";
        cin >> cost;
        cout << "Total Bill: Rs. " << cost << endl;
    }
};

// -------------------- GLOBAL STORAGE --------------------
vector<Customer> customers;
vector<Vehicle> vehicles;
vector<Service> services;

// -------------------- FUNCTIONS --------------------
void addCustomer() {
    Customer c;
    c.addCustomer();
    c.saveToFile();
    customers.push_back(c);
    cout << "Customer Added Successfully!\n";
}

void addVehicle() {
    Vehicle v;
    v.addVehicle();
    vehicles.push_back(v);
    cout << "Vehicle Added Successfully!\n";
}

void bookService() {
    Service s;
    s.bookService();
    s.saveToFile();
    services.push_back(s);
    cout << "Service Booked!\n";
}

void showAllCustomers() {
    for (auto &c : customers) {
        c.showCustomer();
    }
}

void showAllServices() {
    for (auto &s : services) {
        s.showService();
    }
}

void searchCustomer() {
    int id;
    cout << "Enter Customer ID to search: ";
    cin >> id;

    bool found = false;
    for (auto &c : customers) {
        if (c.getID() == id) {
            c.showCustomer();
            found = true;
        }
    }

    if (!found)
        cout << "Customer Not Found!\n";
}

void generateBill() {
    DetailedBill b;
    b.generateBill();
}

// -------------------- MAIN --------------------
int main() {
    int choice;

    do {
        cout << "\n===== SMART VEHICLE SERVICE CENTER =====\n";
        cout << "1. Add Customer\n";
        cout << "2. Add Vehicle\n";
        cout << "3. Book Service\n";
        cout << "4. Show Customers\n";
        cout << "5. Show Services\n";
        cout << "6. Search Customer\n";
        cout << "7. Generate Bill\n";
        cout << "8. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {
        case 1: addCustomer(); break;
        case 2: addVehicle(); break;
        case 3: bookService(); break;
        case 4: showAllCustomers(); break;
        case 5: showAllServices(); break;
        case 6: searchCustomer(); break;
        case 7: generateBill(); break;
        case 8: cout << "Exiting...\n"; break;
        default: cout << "Invalid Choice!\n";
        }

    } while (choice != 8);

    return 0;
}
