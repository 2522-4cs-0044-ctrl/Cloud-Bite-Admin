#include <iostream>
#include "Models/RiderModel.h"
using namespace std;
// Main function to test RiderModel
int main()
{
    cout << "===== CLOUD BITE RIDER MODEL TEST =====" << endl;
    // Create RiderModel object
    RiderModel riderModel;
    try
    {
        // Create Rider objects
        Rider rider1(201, "Ahmed", "03001234567","Motorcycle", "Available");
        Rider rider2(202, "Usman", "03009876543","Car", "Available");
        // Add Riders
        cout << "\n===== ADDING RIDERS =====" << endl;
        riderModel.addRider(rider1);
        riderModel.addRider(rider2);
        // Display all Riders
        cout << "\n===== VIEWING RIDERS =====" << endl;
        riderModel.viewRiders();
        // Display total Rider count
        cout << "\nTotal Riders: "<< riderModel.getRiderCount() << endl;
        // Update Rider information
        cout << "\n===== UPDATING RIDER =====" << endl;
        riderModel.updateRider(
            201,
            "Ali",
            "03111234567",
            "Bike",
            "Available"
        );
        // Assign Rider to an Order
        cout << "\n===== ASSIGNING RIDER =====" << endl;
        riderModel.assignRiderToOrder(201);

        // Display updated Rider information
        riderModel.viewRiders();

        // Find Rider by ID
        cout << "\n===== SEARCHING RIDER =====" << endl;

        const Rider* foundRider = riderModel.findRider(202);

        if (foundRider != nullptr)
        {
            foundRider->displayRider();
        }

        // Delete Rider
        cout << "\n===== DELETING RIDER =====" << endl;

        riderModel.deleteRider(202);

        // Display remaining Riders
        riderModel.viewRiders();

        // Display final Rider count
        cout << "\nFinal Rider Count: "
             << riderModel.getRiderCount() << endl;
    }
    catch (const exception& error)
    {
        // Display any exception
        cout << "Error: " << error.what() << endl;
    }

    return 0;
}
