#ifndef RIDER_MODEL_H
#define RIDER_MODEL_H
#include <iostream>
#include <vector>
#include <stdexcept>
#include <fstream>
#include <sstream>
#include "Rider.h"
using namespace std;
// RiderModel manages Rider records and file storage
class RiderModel
{
private:
    // Vector stores multiple Rider objects
    vector<Rider> riders;
    // File name used to store Rider records
    const string fileName = "riders.txt";
    // Save all Riders into the file
    void saveToFile()
    {
        // Open file in write mode
        ofstream file(fileName);

        // Check whether file opened successfully
        if (!file)
        {
            throw runtime_error("Unable to save Rider data!");
        }

        // Write every Rider into the file
        for (const Rider& rider : riders)
        {
            file << rider.getRiderId() << "|"
                 << rider.getRiderName() << "|"
                 << rider.getPhoneNumber() << "|"
                 << rider.getVehicleType() << "|"
                 << rider.getAvailabilityStatus() << endl;
        }

        // Close the file
        file.close();
    }

    // Load previously saved Riders from the file
    void loadFromFile()
    {
        // Open file in read mode
        ifstream file(fileName);

        // If file does not exist, start with an empty list
        if (!file)
        {
            return;
        }

        // Variable to read each file line
        string line;

        // Read file one line at a time
        while (getline(file, line))
        {
            // Create string stream for splitting data
            stringstream stream(line);

            // Variables for Rider information
            string idText;
            string name;
            string phone;
            string vehicle;
            string status;

            // Extract Rider information
            getline(stream, idText, '|');
            getline(stream, name, '|');
            getline(stream, phone, '|');
            getline(stream, vehicle, '|');
            getline(stream, status);

            try
            {
                // Convert Rider ID into integer
                int id = stoi(idText);

                // Create Rider object
                Rider rider(id, name, phone, vehicle, status);

                // Add loaded Rider to vector
                riders.push_back(rider);
            }
            catch (const exception&)
            {
                // Skip invalid or incomplete file records
                continue;
            }
        }

        // Close the file
        file.close();
    }

public:

    // Constructor loads previously saved Rider records
    RiderModel()
    {
        loadFromFile();

        cout << "Rider Model Initialized Successfully!" << endl;
    }

    // Add a new Rider
    void addRider(const Rider& rider)
    {
        // Check whether Rider ID already exists
        for (const Rider& existingRider : riders)
        {
            if (existingRider.getRiderId() == rider.getRiderId())
            {
                throw invalid_argument("Rider ID already exists!");
            }
        }

        // Add Rider to vector
        riders.push_back(rider);

        // Save updated Rider list
        saveToFile();

        cout << "Rider added successfully!" << endl;
    }

    // Display all Riders
    void viewRiders() const
    {
        // Check whether Rider list is empty
        if (riders.empty())
        {
            cout << "No riders available!" << endl;
            return;
        }

        cout << "\n===== ALL RIDERS =====" << endl;

        // Display every Rider
        for (const Rider& rider : riders)
        {
            rider.displayRider();
        }
    }

    // Update Rider information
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
                // Update Rider details
                rider.setRiderName(name);
                rider.setPhoneNumber(phone);
                rider.setVehicleType(vehicle);
                rider.setAvailabilityStatus(status);

                // Save updated information
                saveToFile();

                cout << "Rider updated successfully!" << endl;
                return;
            }
        }

        // Throw exception if Rider does not exist
        throw runtime_error("Rider not found!");
    }

    // Delete Rider
    void deleteRider(int riderId)
    {
        // Search Rider by ID
        for (int i = 0; i < static_cast<int>(riders.size()); i++)
        {
            if (riders[i].getRiderId() == riderId)
            {
                // Remove Rider from vector
                riders.erase(riders.begin() + i);

                // Save updated Rider list
                saveToFile();

                cout << "Rider deleted successfully!" << endl;
                return;
            }
        }

        // Throw exception if Rider does not exist
        throw runtime_error("Rider not found!");
    }

    // Find Rider using ID
    const Rider* findRider(int riderId) const
    {
        // Search for matching Rider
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

    // Return total Rider count
    int getRiderCount() const
    {
        return static_cast<int>(riders.size());
    }

    // Assign an available Rider to an Order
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

                // Change Rider status to Busy
                rider.setAvailabilityStatus("Busy");

                // Save changed availability
                saveToFile();

                cout << "Rider assigned to order successfully!" << endl;
                return;
            }
        }

        // Throw exception if Rider does not exist
        throw runtime_error("Rider not found!");
    }
};

#endif
