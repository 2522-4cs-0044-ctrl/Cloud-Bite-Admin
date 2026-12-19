#ifndef DELIVERY_ZONE_VIEW_H
#define DELIVERY_ZONE_VIEW_H
#include <iostream>
#include "../Models/DeliveryZone.h"
using namespace std;
// View class handles Delivery Zone display
class DeliveryZoneView
{
public:
    // Display delivery zone management heading
    void displayHeading()
    {
        cout << "\n==================================" << endl;
        cout << "     CLOUD BITE DELIVERY ZONES" << endl;
        cout << "==================================" << endl;
    }
    // Display delivery zone menu
    void displayMenu()
    {
        cout << "\n1. Add Delivery Zone" << endl;
        cout << "2. View Delivery Zones" << endl;
        cout << "3. Update Delivery Zone" << endl;
        cout << "4. Delete Delivery Zone" << endl;
        cout << "5. Search Delivery Zone" << endl;
        cout << "6. Check Zone Availability" << endl;
        cout << "0. Exit" << endl;
    }
    // Display one delivery zone
    void displayZone(const DeliveryZone& zone)
    {
        zone.displayZone();
    }
    // Display success message
    void displaySuccess(string message)
    {
        cout << "\nSUCCESS: " << message << endl;
    }

    // Display error message
    void displayError(string message)
    {
        cout << "\nERROR: " << message << endl;
    }
};
#endif
