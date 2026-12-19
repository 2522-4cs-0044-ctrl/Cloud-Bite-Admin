#ifndef RIDER_CONTROLLER_H
#define RIDER_CONTROLLER_H
#include <iostream>
#include "../Models/RiderModel.h"
#include "../Views/RiderView.h"
using namespace std;
// Controller connects RiderView with RiderModel
class RiderController
{
private:
    // Model object manages Rider data
    RiderModel& model;
    // View object handles input and output
    RiderView& view;
public:
    // Constructor initializes Model and View references
    RiderController(RiderModel& riderModel, RiderView& riderView)
        : model(riderModel), view(riderView)
    {
    }
    // Main function to run Rider Management
    void run()
    {
        int choice;

        // Repeat menu until Admin chooses Exit
        do
        {
            view.showMenu();
            // Read Admin choice
            if (!(cin >> choice))
            {
                cin.clear();
                cin.ignore(10000, '\n');
                view.showError("Please enter a valid number!");
                continue;
            }
            try
            {
                // Perform operation according to choice
                switch (choice)
                {
                    case 1:
                    {
                        // Get Rider information
                        int id = view.getRiderId();
                        string name = view.getRiderName();
                        string phone = view.getPhoneNumber();
                        string vehicle = view.getVehicleType();
                        string status = view.getAvailabilityStatus();

                        // Create Rider object
                        Rider rider(id, name, phone, vehicle, status);

                        // Add Rider through Model
                        model.addRider(rider);

                        view.showMessage("Rider added successfully!");
                        break;
                    }

                    case 2:
                    {
                        // Display all Riders
                        model.viewRiders();
                        break;
                    }

                    case 3:
                    {
                        // Get Rider ID and updated information
                        int id = view.getRiderId();
                        string name = view.getRiderName();
                        string phone = view.getPhoneNumber();
                        string vehicle = view.getVehicleType();
                        string status = view.getAvailabilityStatus();

                        // Update Rider through Model
                        model.updateRider(id, name, phone, vehicle, status);

                        view.showMessage("Rider updated successfully!");
                        break;
                    }

                    case 4:
                    {
                        // Get ID of Rider to delete
                        int id = view.getRiderId();

                        // Delete Rider through Model
                        model.deleteRider(id);

                        view.showMessage("Rider deleted successfully!");
                        break;
                    }

                    case 5:
                    {
                        // Get Rider ID for Order assignment
                        int id = view.getRiderId();

                        // Assign available Rider to Order
                        model.assignRiderToOrder(id);

                        view.showMessage("Rider assigned successfully!");
                        break;
                    }

                    case 6:
                    {
                        // Search Rider using ID
                        int id = view.getRiderId();

                        const Rider* rider = model.findRider(id);

                        // Display Rider if found
                        if (rider != nullptr)
                        {
                            view.displayRider(*rider);
                        }
                        else
                        {
                            view.showError("Rider not found!");
                        }

                        break;
                    }

                    case 7:
                    {
                        // Exit Rider Management
                        view.showMessage("Exiting Rider Management...");
                        break;
                    }

                    default:
                    {
                        // Handle invalid menu choice
                        view.showError("Invalid menu choice!");
                    }
                }
            }
            catch (const exception& error)
            {
                // Handle Model and Rider validation errors
                view.showError(error.what());
            }

        } while (choice != 7);
    }
};

#endif
