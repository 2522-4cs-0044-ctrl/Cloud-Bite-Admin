#ifndef FOODCONTROLLER_H
#define FOODCONTROLLER_H
#include <iostream>
#include <limits>
#include <stdexcept>                 // Exception handling
#include "../Models/FoodModel.h"
#include "../Views/FoodView.h"

using namespace std;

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
        int choice = 0;              // Store admin menu choice

        do
        {
            view.showMenu();         // Display menu

            cin >> choice;           // Get admin choice

            // Check whether input is valid
            if (cin.fail())
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "\nInvalid input! Enter a number." << endl;
                continue;
            }

            // Clear input buffer
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            switch (choice)
            {
                case 1:
                {
                    try
                    {
                        // Get food details
                        string name = view.getFoodName();
                        double price = view.getFoodPrice();

                        // Check whether price input is valid
                        if (cin.fail())
                        {
                            cin.clear();
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            throw invalid_argument("Invalid food price!");
                        }

                        // Clear input buffer
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        // Create Food object
                        Food food(name, price);

                        // Add food through Model
                        model.addFood(food);

                        cout << "\nFood added successfully!" << endl;
                    }
                    catch (const exception& e)
                    {
                        // Display exception message
                        cout << "\nError: " << e.what() << endl;
                    }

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
                    try
                    {
                        // Display existing food records
                        model.viewFoods();

                        // Check whether any food exists
                        if (model.getFoodCount() == 0)
                        {
                            break;
                        }

                        // Get food number
                        int number = view.getFoodNumber();

                        // Validate food number input
                        if (cin.fail())
                        {
                            cin.clear();
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            throw invalid_argument("Invalid food number!");
                        }

                        // Clear input buffer
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        // Get updated details
                        string newName = view.getFoodName();
                        double newPrice = view.getFoodPrice();

                        // Validate updated price input
                        if (cin.fail())
                        {
                            cin.clear();
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            throw invalid_argument("Invalid food price!");
                        }

                        // Clear input buffer
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        // Update selected food
                        bool updated = model.updateFood(number - 1, newName, newPrice);

                        // Display result
                        if (updated)
                        {
                            cout << "\nFood updated successfully!" << endl;
                        }
                        else
                        {
                            cout << "\nFood not found!" << endl;
                        }
                    }
                    catch (const exception& e)
                    {
                        // Display exception message
                        cout << "\nError: " << e.what() << endl;
                    }

                    break;
                }

                case 4:
                {
                    // Display food records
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

                    // Delete selected food
                    bool deleted = model.deleteFood(number - 1);

                    // Display result
                    if (deleted)
                    {
                        cout << "\nFood deleted successfully!" << endl;
                    }
                    else
                    {
                        cout << "\nFood not found!" << endl;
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
                    cout << "\nInvalid choice! Try again." << endl;
                }
            }

        } while (choice != 5);
    }
};

#endif
