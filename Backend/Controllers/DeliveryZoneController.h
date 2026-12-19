#ifndef DELIVERY_ZONE_CONTROLLER_H
#define DELIVERY_ZONE_CONTROLLER_H
#include "../Models/DeliveryZoneModel.h"
#include "../Views/DeliveryZoneView.h"
using namespace std;
// Controller connects Model and View
class DeliveryZoneController
{
private:
    // Model object handles data and file operations
    DeliveryZoneModel model;
    // View object handles display
    DeliveryZoneView view;
public:
    // Constructor
    DeliveryZoneController()
    {
        cout << "Delivery Zone Controller Initialized!" << endl;
    }
    // Add a new delivery zone
    void addDeliveryZone(int id, string name, double charges, bool available)
    {
        try
        {
            model.addZone(DeliveryZone(id, name, charges, available));
            view.displaySuccess("Delivery Zone Added!");
        }
        catch (const exception& error)
        {
            view.displayError(error.what());
        }
    }
    // Display all delivery zones
    void viewDeliveryZones()
    {
        view.displayHeading();
        model.viewZones();
    }
    // Update an existing delivery zone
    void updateDeliveryZone(int id, string name, double charges, bool available)
    {
        try
        {
            model.updateZone(id, name, charges, available);
        }
        catch (const exception& error)
        {
            view.displayError(error.what());
        }
    }

    // Delete a delivery zone
    void deleteDeliveryZone(int id)
    {
        try
        {
            model.deleteZone(id);
        }
        catch (const exception& error)
        {
            view.displayError(error.what());
        }
    }

    // Search for a delivery zone
    void searchDeliveryZone(int id)
    {
        const DeliveryZone* zone = model.findZone(id);

        if (zone != nullptr)
        {
            view.displayZone(*zone);
        }
        else
        {
            view.displayError("Delivery Zone Not Found!");
        }
    }

    // Check delivery zone availability
    void checkZoneAvailability(int id)
    {
        if (model.isZoneAvailable(id))
        {
            view.displaySuccess("This Zone Is Available!");
        }
        else
        {
            view.displayError("This Zone Is Unavailable!");
        }
    }

    // Display total delivery zones
    void displayZoneCount()
    {
        cout << "\nTotal Delivery Zones: "
             << model.getZoneCount() << endl;
    }
};

#endif
