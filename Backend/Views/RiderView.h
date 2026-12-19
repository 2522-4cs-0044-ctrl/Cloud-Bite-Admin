#ifndef RIDER_VIEW_H
#define RIDER_VIEW_H
#include <iostream>
#include <string>
#include "../Models/Rider.h"
using namespace std;
// RiderView handles all Rider input and output
class RiderView
{
public:
    // Display Rider Management Menu
    void showMenu()
    {
        cout << "\n===== CLOUD BITE RIDER MANAGEMENT =====" << endl;
        cout << "1. Add Rider" << endl;
        cout << "2. View All Riders" << endl;
        cout << "3. Update Rider" << endl;
        cout << "4. Delete Rider" << endl;
        cout << "5. Assign Rider to Order" << endl;
        cout << "6. Search Rider" << endl;
        cout << "7. Exit" << endl;
        cout << "Enter your choice: ";
    }
    // Get Rider ID from Admin
    int getRiderId()
    {
        int id;
        cout << "Enter Rider ID: ";
        cin >> id;
        return id;
    }
    // Get Rider Name
    string getRiderName()
    {
        string name;
        cout << "Enter Rider Name: ";
        getline(cin >> ws, name);
        return name;
    }

    // Get Rider Phone Number
    string getPhoneNumber()
    {
        string phone;
        cout << "Enter Phone Number: ";
        getline(cin >> ws, phone);
        return phone;
    }

    // Get Rider Vehicle Type
    string getVehicleType()
    {
        string vehicle;
        cout << "Enter Vehicle Type: ";
        getline(cin >> ws, vehicle);
        return vehicle;
    }

    // Get Rider Availability Status
    string getAvailabilityStatus()
    {
        string status;
        cout << "Enter Availability (Available/Busy): ";
        getline(cin >> ws, status);
        return status;
    }

    // Display a single Rider
    void displayRider(const Rider& rider)
    {
        rider.displayRider();
    }

    // Display success message
    void showMessage(string message)
    {
        cout << "\n" << message << endl;
    }

    // Display error message
    void showError(string message)
    {
        cout << "\nError: " << message << endl;
    }
};

#endif
