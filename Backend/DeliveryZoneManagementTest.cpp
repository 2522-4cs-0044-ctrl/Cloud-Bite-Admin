#include <iostream>
#include "Controllers/DeliveryZoneController.h"
using namespace std;
int main()
{
    // Create Controller object
    DeliveryZoneController controller;
    cout << "\n===== CLOUD BITE DELIVERY ZONE MVC TEST =====" << endl;
    // Add delivery zones
    cout << "\n===== ADD DELIVERY ZONES =====" << endl;
    controller.addDeliveryZone(601, "PECHS", 150, true);
    controller.addDeliveryZone(602, "DHA", 200, true);
    controller.addDeliveryZone(603, "Malir", 250, false);
    // Display all zones
    cout << "\n===== VIEW DELIVERY ZONES =====" << endl;
    controller.viewDeliveryZones();
    // Update a zone
    cout << "\n===== UPDATE DELIVERY ZONE =====" << endl;
    controller.updateDeliveryZone(601, "PECHS Block 2", 180, true);
    // Search a zone
    cout << "\n===== SEARCH DELIVERY ZONE =====" << endl;
    controller.searchDeliveryZone(602);
    // Check availability
    cout << "\n===== CHECK AVAILABILITY =====" << endl;
    controller.checkZoneAvailability(601);
    controller.checkZoneAvailability(603);
    // Display total zones
    controller.displayZoneCount();
    // Delete a zone
    cout << "\n===== DELETE DELIVERY ZONE =====" << endl;
    controller.deleteDeliveryZone(603);
    // Display remaining zones
    cout << "\n===== FINAL DELIVERY ZONES =====" << endl;
    controller.viewDeliveryZones();
    cout << "\n===== MVC TEST COMPLETED =====" << endl;
    return 0;
}
