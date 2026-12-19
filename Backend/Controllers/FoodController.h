

#ifndef FOODCONTROLLER_H
#define FOODCONTROLLER_H

#include <iostream>                 // Input and output library
#include <limits>                   // Clear input buffer
#include "../Models/FoodModel.h"    // Include FoodModel
#include "../Views/FoodView.h"      // Include FoodView

using namespace std;                // Use standard namespace

// FoodController connects Model and View
class FoodController
{
private:

    FoodModel& model;                // Reference to FoodModel
    FoodView& view;                  // Reference to FoodView

public:

    // Constructor connects Model and View
    FoodController(FoodModel& foodModel, FoodView& foodView)
        : model(foodModel), view(foodView)
    {
    }

    // Start food management system
    void run()
    {
        int choice;                  // Store Admin menu choice

        // Repeat menu until Admin exits
        do
        {
            view.showMenu();         // Display menu

            cin >> choice;           // Read Admin choice

            // Check whether input is valid
            if (cin.fail())
            {
                cin.clear();         // Clear input error
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "\nInvalid input! Enter a number." << endl;
                continue;
            }

            // Clear remaining input from buffer
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            // Perform operation according to Admin choice
            switch (choice)
            {
                case 1:
                {
                    // Get food details from View
                    string name = view.getFoodName();
                    double price = view.getFoodPrice();

                    // Check whether price input is valid
                    if (cin.fail())
                    {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "\nInvalid price!" << endl;
                        break;
                    }

                    // Clear input buffer
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    // Create Food object
                    Food food(name, price);

                    // Add food through Model
                    model.addFood(food);

                    // Display success message
                    view.showSuccessMessage();

                    break;
                }

                case 2:
                {
                    // Display all food records
                    model.viewFoods();

                    break;
                }

                case 3:
                {
                    // Display existing food records
                    model.viewFoods();

                    // Check whether any food exists
                    if (model.getFoodCount() == 0)
                    {
                        break;
                    }

                    // Get selected food number
                    int number = view.getFoodNumber();

                    // Check whether number input is valid
                    if (cin.fail())
                    {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "\nInvalid food number!" << endl;
                        break;
                    }

                    // Clear input buffer
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    // Get updated food details
                    string newName = view.getFoodName();
                    double newPrice = view.getFoodPrice();

                    // Check whether price input is valid
                    if (cin.fail())
                    {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "\nInvalid price!" << endl;
                        break;
                    }

                    // Clear input buffer
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    // Update selected food through Model
                    bool updated = model.updateFood(number - 1, newName, newPrice);

                    // Display result
                    if (updated)
                    {
                        view.showUpdateMessage();
                    }
                    else
                    {
                        view.showErrorMessage();
                    }

                    break;
                }

                case 4:
                {
                    // Display food records before deletion
                    model.viewFoods();

                    // Check whether any food exists
                    if (model.getFoodCount() == 0)
                    {
                        break;
                    }

                    // Get food number to delete
                    int number = view.getFoodNumber();

                    // Check whether number input is valid
                    if (cin.fail())
                    {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "\nInvalid food number!" << endl;
                        break;
                    }

                    // Clear input buffer
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    // Delete selected food through Model
                    bool deleted = model.deleteFood(number - 1);

                    // Display deletion result
                    if (deleted)
                    {
                        view.showDeleteMessage();
                    }
                    else
                    {
                        view.showErrorMessage();
                    }

                    break;
                }

                case 5:
                {
                    // Display exit message
                    view.showExitMessage();

                    break;
                }

                default:
                {
                    // Handle invalid menu choice
                    cout << "\nInvalid choice! Try again." << endl;
                }
            }

        } while (choice != 5);       // Continue until Admin exits
    }
};

#endif

