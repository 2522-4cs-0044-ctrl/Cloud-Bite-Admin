
#ifndef FOODVIEW_H
#define FOODVIEW_H

#include <iostream>                // Input and output library
#include <string>                  // String data type

using namespace std;               // Use standard namespace

// FoodView handles user input and output
class FoodView
{
public:

    // Display food management menu
    void showMenu()
    {
        cout << "\n===== CLOUD BITE FOOD MANAGEMENT =====" << endl;
        cout << "1. Add Food" << endl;
        cout << "2. View Foods" << endl;
        cout << "3. Update Food" << endl;
        cout << "4. Delete Food" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice: ";
    }

    // Get food name from Admin
    string getFoodName()
    {
        string name;                // Store food name

        cout << "\nEnter Food Name: ";
        getline(cin, name);         // Read complete food name

        return name;                // Return food name
    }

    // Get food price from Admin
    double getFoodPrice()
    {
        double price;               // Store food price

        cout << "Enter Food Price: ";
        cin >> price;               // Read food price

        return price;               // Return food price
    }

    // Get food number from Admin
    int getFoodNumber()
    {
        int number;                 // Store selected food number

        cout << "\nEnter Food Number: ";
        cin >> number;              // Read food number

        return number;              // Return selected number
    }

    // Display add success message
    void showSuccessMessage()
    {
        cout << "\nFood added successfully!" << endl;
    }

    // Display update success message
    void showUpdateMessage()
    {
        cout << "\nFood updated successfully!" << endl;
    }

    // Display delete success message
    void showDeleteMessage()
    {
        cout << "\nFood deleted successfully!" << endl;
    }

    // Display error message
    void showErrorMessage()
    {
        cout << "\nFood not found!" << endl;
    }

    // Display exit message
    void showExitMessage()
    {
        cout << "\nThank you for using Cloud Bite!" << endl;
    }
};

#endif

