#ifndef RIDER_MODEL_H
#define RIDER_MODEL_H
#include <iostream>
#include <vector>
#include <stdexcept>
#include "Rider.h"
using namespace std;
// RiderModel manages all Rider records
class RiderModel
{
private:
    // Vector stores multiple Rider objects
    vector<Rider> riders;
public:
    // Constructor
    RiderModel()
    {
        cout << "Rider Model Initialized Successfully!" << endl;
    }
    // Function to add a new Rider
    void addRider(const Rider& rider)
    {
        // Check if Rider ID already exists
        for (const Rider& existingRider : riders)
        {
            if (existingRider.getRiderId() == rider.getRiderId())
            {
                throw invalid_argument("Rider ID already exists!");
            }
        }
        // Add Rider to vector
        riders.push_back(rider);

        cout << "Rider added successfully!" << endl;
    }
    // Function to display all Riders
    void viewRiders() const
    {
        // Check whether Rider list is empty
        if (riders.empty())
        {
            cout << "No riders available!" << endl;
            return;
        }
        cout << "\n===== ALL RIDERS =====" << endl;
        // Display each Rider
        for (const Rider& rider : riders)
        {
            rider.displayRider();
        }
    }
    // Function to update Rider information
    void updateRider(
        int riderId,
        string name,
        string phone,
        string vehicle,
        string status
    )
    {
        // Search Rider by ID
        for (Rider& rider : riders)
        {
            if (rider.getRiderId() == riderId)
            {
                // Update Rider information
                rider.setRiderName(name);
                rider.setPhoneNumber(phone);
                rider.setVehicleType(vehicle);
                rider.setAvailabilityStatus(status);
                cout << "Rider updated successfully!" << endl;
                return;
            }
        }
        // Throw exception if Rider does not exist
        throw runtime_error("Rider not found!");
    }
    // Function to delete a Rider
    void deleteRider(int riderId)
    {
        // Search Rider by ID
        for (int i = 0; i < static_cast<int>(riders.size()); i++)
        {
            if (riders[i].getRiderId() == riderId)
            {
                // Remove Rider from vector
                riders.erase(riders.begin() + i);
                cout << "Rider deleted successfully!" << endl;
                return;
            }
        }
        // Throw exception if Rider does not exist
        throw runtime_error("Rider not found!");
    }
    // Function to find a Rider by ID
    const Rider* findRider(int riderId) const
    {
        // Search Rider in vector
        for (const Rider& rider : riders)
        {
            if (rider.getRiderId() == riderId)
            {
                return &rider;
            }
        }
        // Return nullptr if Rider is not found
        return nullptr;
    }
    // Function to get total number of Riders
    int getRiderCount() const
    {
        return static_cast<int>(riders.size());
    }
    // Function to assign Rider to an Order
    void assignRiderToOrder(int riderId)
    {
        // Search Rider by ID
        for (Rider& rider : riders)
        {
            if (rider.getRiderId() == riderId)
            {
                // Check Rider availability
                if (rider.getAvailabilityStatus() != "Available")
                {
                    throw runtime_error("Rider is not available!");
                }
                // Change Rider status after assignment
                rider.setAvailabilityStatus("Busy");

                cout << "Rider assigned to order successfully!" << endl;
                return;
            }
        }
        // Throw exception if Rider does not exist
        throw runtime_error("Rider not found!");
    }
};

#endif
