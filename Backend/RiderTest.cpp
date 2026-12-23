#include <iostream>
#include "Models/Rider.h"
using namespace std;
// Main function to test Rider class
int main()
{
    cout << "===== CLOUD BITE RIDER TEST =====" << endl;
    // Create first Rider object
    Rider rider1(
        201,
        "Ahmed",
        "03042322619",
        "Motorcycle",
        "Available"
    );
    // Display Rider information
    rider1.displayRider();
    // Update Rider information
    cout << "\n===== UPDATING RIDER INFORMATION =====" << endl;
    rider1.setRiderName("Ali");
    rider1.setPhoneNumber("03111234567");
    rider1.setVehicleType("Bike");
    rider1.setAvailabilityStatus("Busy");
    // Display updated information
    rider1.displayRider();
    // Test invalid Rider using exception handling
    cout << "\n===== INVALID RIDER TEST =====" << endl;
    try
    {
        // Create Rider with invalid ID
        Rider rider2(
            0,
            "Usman",
            "03009876543",
            "Motorcycle",
            "Available"
        );
    }
    catch (const exception& error)
    {
        // Display exception message
        cout << "Error: " << error.what() << endl;
    }

    return 0;
}
