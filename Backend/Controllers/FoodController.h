#ifndef FOODCONTROLLER_H
#define FOODCONTROLLER_H
#include <iostream>                 // Input and output
#include <limits>                   // Clear input buffer
#include "../Models/FoodModel.h"    // Include FoodModel
#include "../Views/FoodView.h"      // Include FoodView
using namespace std;
// FoodController connects Model and View
class FoodController
{
private:
    FoodModel& model;               // Reference to FoodModel
    FoodView& view;                 // Reference to FoodView
public:

    // Constructor receives Model and View objects
    FoodController(FoodModel& foodModel, FoodView& foodView)
        : model(foodModel), view(foodView)
    {
    }
    // Start food management system
    void run()
    {
        int choice;                 // Store Admin menu choice
        do
        {
            view.showMenu();        // Display menu
            cin >> choice;          // Read Admin choice
            // Check whether input is valid
            if (cin.fail())
            {
                cin.clear();        // Clear input error
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "\nInvalid input! Enter a number." << endl;
                continue;
            }
            // Clear remaining input from buffer
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            // Perform operation according to choice
            switch (choice)
            {
                case 1:
                {
                    // Get food details from View
                    string name = view.getFoodName();
                    double price = view.getFoodPrice();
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
        } while (choice != 3);      // Continue until Admin exits
    }
};
#endif
