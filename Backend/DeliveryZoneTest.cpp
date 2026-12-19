#include <iostream>
#include "Models/DeliveryZoneModel.h"
using namespace std;
int main()
{
    try
    {
        // Create Delivery Zone Model object
        DeliveryZoneModel zoneModel;

        cout << "===== CLOUD BITE DELIVERY ZONE TEST =====" << endl;

        // Add delivery zones
        cout << "\n===== ADDING DELIVERY ZONES =====" << endl;

        zoneModel.addZone(DeliveryZone(501, "Gulshan", 150, true));
        zoneModel.addZone(DeliveryZone(502, "North Nazimabad", 200, true));
        zoneModel.addZone(DeliveryZone(503, "Clifton", 250, false));

        // Display all delivery zones
        cout << "\n===== ALL DELIVERY ZONES =====" << endl;
        zoneModel.viewZones();

        // Update a delivery zone
        cout << "\n===== UPDATING DELIVERY ZONE =====" << endl;
        zoneModel.updateZone(501, "Gulshan-e-Iqbal", 180, true);

        // Display updated zones
        zoneModel.viewZones();

        // Search for a delivery zone
        cout << "\n===== SEARCHING DELIVERY ZONE =====" << endl;

        const DeliveryZone* foundZone = zoneModel.findZone(502);

        if (foundZone != nullptr)
        {
            foundZone->displayZone();
        }
        else
        {
            cout << "Delivery zone not found!" << endl;
        }

        // Check zone availability
        cout << "\n===== CHECKING ZONE AVAILABILITY =====" << endl;

        if (zoneModel.isZoneAvailable(501))
            cout << "Zone 501 is available." << endl;
        else
            cout << "Zone 501 is unavailable." << endl;

        // Display total zone count
        cout << "\nTotal Delivery Zones: "
             << zoneModel.getZoneCount() << endl;

        // Delete a delivery zone
        cout << "\n===== DELETING DELIVERY ZONE =====" << endl;
        zoneModel.deleteZone(503);

        // Display remaining zones
        zoneModel.viewZones();

        cout << "\n===== DELIVERY ZONE TEST COMPLETED =====" << endl;
    }
    catch (const exception& error)
    {
        // Handle any exception
        cout << "Error: " << error.what() << endl;
    }

    return 0;
}
