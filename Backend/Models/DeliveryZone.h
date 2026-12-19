#ifndef DELIVERY_ZONE_H
#define DELIVERY_ZONE_H
#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;
// DeliveryZone represents one delivery area
class DeliveryZone
{
private:
    // Private data members for data hiding
    int zoneId;
    string zoneName;
    double deliveryCharges;
    bool isAvailable;
public:
    // Parameterized constructor
    DeliveryZone(int id, string name, double charges, bool available)
    {
        // Validate Zone ID
        if (id <= 0)
        {
            throw invalid_argument("Zone ID must be positive!");
        }

        // Validate Zone Name
        if (name.empty())
        {
            throw invalid_argument("Zone name cannot be empty!");
        }

        // Validate Delivery Charges
        if (charges < 0)
        {
            throw invalid_argument("Delivery charges cannot be negative!");
        }

        // Initialize Zone information
        zoneId = id;
        zoneName = name;
        deliveryCharges = charges;
        isAvailable = available;
    }

    // Getter for Zone ID
    int getZoneId() const
    {
        return zoneId;
    }

    // Getter for Zone Name
    string getZoneName() const
    {
        return zoneName;
    }

    // Getter for Delivery Charges
    double getDeliveryCharges() const
    {
        return deliveryCharges;
    }

    // Getter for Zone Availability
    bool getAvailability() const
    {
        return isAvailable;
    }

    // Update Zone Name
    void setZoneName(string name)
    {
        if (name.empty())
        {
            throw invalid_argument("Zone name cannot be empty!");
        }

        zoneName = name;
    }

    // Update Delivery Charges
    void setDeliveryCharges(double charges)
    {
        if (charges < 0)
        {
            throw invalid_argument("Delivery charges cannot be negative!");
        }

        deliveryCharges = charges;
    }

    // Update Zone Availability
    void setAvailability(bool available)
    {
        isAvailable = available;
    }

    // Display Delivery Zone information
    void displayZone() const
    {
        cout << "\n===== DELIVERY ZONE INFORMATION =====" << endl;
        cout << "Zone ID: " << zoneId << endl;
        cout << "Zone Name: " << zoneName << endl;
        cout << "Delivery Charges: PKR " << deliveryCharges << endl;
        cout << "Availability: "
             << (isAvailable ? "Available" : "Unavailable") << endl;
    }
};

#endif
