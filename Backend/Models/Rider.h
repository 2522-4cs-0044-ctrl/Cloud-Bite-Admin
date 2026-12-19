#ifndef RIDER_H
#define RIDER_H
#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;
// Rider class represents a delivery rider
class Rider
{
private:
    // Private data members for data hiding
    int riderId;
    string riderName;
    string phoneNumber;
    string vehicleType;
    string availabilityStatus;
public:
    // Parameterized constructor
    Rider(int id, string name, string phone,
          string vehicle, string status)
    {
        // Validate Rider ID
        if (id <= 0)
        {
            throw invalid_argument("Rider ID must be positive!");
        }
        // Validate Rider Name
        if (name.empty())
        {
            throw invalid_argument("Rider name cannot be empty!");
        }
        // Validate Phone Number
        if (phone.empty())
        {
            throw invalid_argument("Phone number cannot be empty!");
        }
        // Validate Vehicle Type
        if (vehicle.empty())
        {
            throw invalid_argument("Vehicle type cannot be empty!");
        }
        // Validate Availability Status
        if (status.empty())
        {
            throw invalid_argument("Availability status cannot be empty!");
        }
        // Initialize Rider information
        riderId = id;
        riderName = name;
        phoneNumber = phone;
        vehicleType = vehicle;
        availabilityStatus = status;
    }
    // Getter for Rider ID
    int getRiderId() const
    {
        return riderId;
    }
    // Getter for Rider Name
    string getRiderName() const
    {
        return riderName;
    }
    // Getter for Phone Number
    string getPhoneNumber() const
    {
        return phoneNumber;
    }
    // Getter for Vehicle Type
    string getVehicleType() const
    {
        return vehicleType;
    }
    // Getter for Availability Status
    string getAvailabilityStatus() const
    {
        return availabilityStatus;
    }
    // Setter to update Rider Name
    void setRiderName(string name)
    {
        if (name.empty())
        {
            throw invalid_argument("Rider name cannot be empty!");
        }
        riderName = name;
    }
    // Setter to update Phone Number
    void setPhoneNumber(string phone)
    {
        if (phone.empty())
        {
            throw invalid_argument("Phone number cannot be empty!");
        }
        phoneNumber = phone;
    }
    // Setter to update Vehicle Type
    void setVehicleType(string vehicle)
    {
        if (vehicle.empty())
        {
            throw invalid_argument("Vehicle type cannot be empty!");
        }
        vehicleType = vehicle;
    }
    // Setter to update Availability Status
    void setAvailabilityStatus(string status)
    {
        if (status.empty())
        {
            throw invalid_argument("Availability status cannot be empty!");
        }
        availabilityStatus = status;
    }
    // Display complete Rider information
    void displayRider() const
    {
        cout << "\n===== RIDER INFORMATION =====" << endl;
        cout << "Rider ID: " << riderId << endl;
        cout << "Rider Name: " << riderName << endl;
        cout << "Phone Number: " << phoneNumber << endl;
        cout << "Vehicle Type: " << vehicleType << endl;
        cout << "Availability: " << availabilityStatus << endl;
    }
};
#endif
