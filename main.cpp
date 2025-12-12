#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <vector>
using namespace std;

struct Vehicle {
    string number;
    string owner;
    string type;
    long entryTime;
};

vector<Vehicle> loadVehicles() {
    vector<Vehicle> list;
    ifstream file("parking_data.txt");
    Vehicle v;
    while (file >> v.number >> v.owner >> v.type >> v.entryTime) {
        list.push_back(v);
    }
    return list;
}

void saveVehicles(vector<Vehicle> list) {
    ofstream file("parking_data.txt");
    for (auto &v : list) {
        file << v.number << " " << v.owner << " " << v.type << " " << v.entryTime << endl;
    }
}

void addVehicle() {
    Vehicle v;
    cout << "\nEnter Vehicle Number: ";
    cin >> v.number;
    cout << "Enter Owner Name: ";
    cin >> v.owner;
    cout << "Enter Vehicle Type (Car/Bike): ";
    cin >> v.type;

    v.entryTime = time(0);  // current system time

    ofstream file("parking_data.txt", ios::app);
    file << v.number << " " << v.owner << " " << v.type << " " << v.entryTime << endl;

    cout << "\nVehicle Added Successfully!\n";
}

void removeVehicle() {
    string num;
    cout << "\nEnter Vehicle Number to Remove: ";
    cin >> num;

    vector<Vehicle> list = loadVehicles();
    bool found = false;
    long exitTime = time(0);
    int bill = 0;

    for (int i = 0; i < list.size(); i++) {
        if (list[i].number == num) {
            found = true;
            long duration = (exitTime - list[i].entryTime) / 60; // minutes
            if (duration == 0) duration = 1;

            if (list[i].type == "Car")
                bill = duration * 2;  // 2 Rs per minute
            else
                bill = duration * 1;  // 1 Rs per minute

            cout << "\nVehicle Found!" << endl;
            cout << "Total Parking Time: " << duration << " minutes" << endl;
            cout << "Parking Bill: Rs. " << bill << endl;

            list.erase(list.begin() + i);
            saveVehicles(list);
            break;
        }
    }

    if (!found) {
        cout << "Vehicle Not Found!\n";
    }
}

void showVehicles() {
    vector<Vehicle> list = loadVehicles();
    cout << "\n----- PARKED VEHICLES -----\n";
    cout << "Number\tOwner\tType\tEntryTime\n";
    for (auto &v : list) {
        cout << v.number << "\t" << v.owner << "\t" << v.type << "\t" << v.entryTime << endl;
    }
}

void showStatus() {
    vector<Vehicle> list = loadVehicles();
    int maxSlots = 50;
    cout << "\nTotal Slots: " << maxSlots;
    cout << "\nOccupied: " << list.size();
    cout << "\nFree: " << maxSlots - list.size() << endl;
}

int main() {
    int choice;
    while (true) {
        cout << "\n----- PARKING LOT MANAGEMENT SYSTEM -----\n";
        cout << "1. Add Vehicle Entry\n";
        cout << "2. Remove Vehicle (Generate Bill)\n";
        cout << "3. Show Parked Vehicles\n";
        cout << "4. Show Parking Status\n";
        cout << "5. Exit\n";
        cout << "-----------------------------------------\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addVehicle(); break;
            case 2: removeVehicle(); break;
            case 3: showVehicles(); break;
            case 4: showStatus(); break;
            case 5: return 0;
            default: cout << "Invalid choice!\n";
        }
    }
}
