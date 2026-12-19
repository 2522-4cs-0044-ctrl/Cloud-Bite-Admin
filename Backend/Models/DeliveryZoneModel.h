#ifndef DELIVERY_ZONE_MODEL_H
#define DELIVERY_ZONE_MODEL_H
#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include "DeliveryZone.h"
using namespace std;
// Model manages all Delivery Zone records
class DeliveryZoneModel
{
private:
    // Store multiple Delivery Zones
    vector<DeliveryZone> zones;
    // File used for permanent storage
    const string fileName = "delivery_zones.txt";
    // Save all Zones into file
    void saveToFile()
    {
        // Open file in write mode
        ofstream file(fileName);

        // Check file opening
        if (!file)
        {
            throw runtime_error("Unable to save Delivery Zones!");
        }

        // Write every Zone into file
        for (const DeliveryZone& zone : zones)
        {
            file << zone.getZoneId() << "|"
                 << zone.getZoneName() << "|"
                 << zone.getDeliveryCharges() << "|"
                 << zone.getAvailability() << endl;
        }

        // Close file
        file.close();
    }

    // Load saved Zones from file
    void loadFromFile()
    {
        // Open file in read mode
        ifstream file(fileName);

        // Return if file does not exist
        if (!file)
        {
            return;
        }

        // Read file line by line
        string line;

        while (getline(file, line))
        {
            // Create stream for splitting fields
            stringstream stream(line);

            // Variables for Zone information
            string idText, name, chargesText, availableText;

            // Extract values
            getline(stream, idText, '|');
            getline(stream, name, '|');
            getline(stream, chargesText, '|');
            getline(stream, availableText);

            try
            {
                // Convert text into required data types
                int id = stoi(idText);
                double charges = stod(chargesText);
                bool available = (availableText == "1");

                // Create Zone object
                DeliveryZone zone(id, name, charges, available);

                // Avoid loading duplicate IDs
                bool duplicate = false;

                for (const DeliveryZone& existing : zones)
                {
                    if (existing.getZoneId() == id)
                    {
                        duplicate = true;
                        break;
                    }
                }

                // Store valid, unique Zone
                if (!duplicate)
                {
                    zones.push_back(zone);
                }
            }
            catch (const exception&)
            {
                // Skip invalid file records
                continue;
            }
        }

        // Close file
        file.close();
    }

public:

    // Constructor loads saved Zones
    DeliveryZoneModel()
    {
        loadFromFile();

        cout << "Delivery Zone Model Initialized!" << endl;
    }

    // Add a new Delivery Zone
    void addZone(const DeliveryZone& zone)
    {
        // Check duplicate Zone ID
        for (const DeliveryZone& existing : zones)
        {
            if (existing.getZoneId() == zone.getZoneId())
            {
                throw invalid_argument("Zone ID already exists!");
            }
        }

        // Add Zone
        zones.push_back(zone);

        // Save updated list
        saveToFile();

        cout << "Delivery Zone added successfully!" << endl;
    }

    // Display all Delivery Zones
    void viewZones() const
    {
        // Check empty list
        if (zones.empty())
        {
            cout << "No Delivery Zones available!" << endl;
            return;
        }

        cout << "\n===== ALL DELIVERY ZONES =====" << endl;

        // Display every Zone
        for (const DeliveryZone& zone : zones)
        {
            zone.displayZone();
        }
    }

    // Update Delivery Zone
    void updateZone(int id, string name, double charges, bool available)
    {
        // Search Zone by ID
        for (DeliveryZone& zone : zones)
        {
            if (zone.getZoneId() == id)
            {
                // Update Zone details
                zone.setZoneName(name);
                zone.setDeliveryCharges(charges);
                zone.setAvailability(available);

                // Save changes
                saveToFile();

                cout << "Delivery Zone updated successfully!" << endl;
                return;
            }
        }

        // Throw error if Zone not found
        throw runtime_error("Delivery Zone not found!");
    }

    // Delete a Delivery Zone
    void deleteZone(int id)
    {
        // Search Zone
        for (int i = 0; i < static_cast<int>(zones.size()); i++)
        {
            if (zones[i].getZoneId() == id)
            {
                // Remove Zone from vector
                zones.erase(zones.begin() + i);

                // Save updated records
                saveToFile();

                cout << "Delivery Zone deleted successfully!" << endl;
                return;
            }
        }

        // Throw error if not found
        throw runtime_error("Delivery Zone not found!");
    }

    // Search Delivery Zone by ID
    const DeliveryZone* findZone(int id) const
    {
        // Search matching Zone
        for (const DeliveryZone& zone : zones)
        {
            if (zone.getZoneId() == id)
            {
                return &zone;
            }
        }

        // Return nullptr when not found
        return nullptr;
    }

    // Check whether a Zone is available
    bool isZoneAvailable(int id) const
    {
        // Find Zone
        const DeliveryZone* zone = findZone(id);

        // Return its availability
        if (zone != nullptr)
        {
            return zone->getAvailability();
        }

        // Handle missing Zone
        throw runtime_error("Delivery Zone not found!");
    }

    // Return total Zone count
    int getZoneCount() const
    {
        return static_cast<int>(zones.size());
    }
};

#endif
