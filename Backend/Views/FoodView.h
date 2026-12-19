#ifndef FOODVIEW_H
#define FOODVIEW_H
#include <iostream>
#include <string>
using namespace std;
// FoodView class handles user input and output
class FoodView
{
public:
    // Display food management menu
    void showMenu()
    {
        cout << "\n===== CLOUD BITE FOOD MANAGEMENT =====" << endl;
        cout << "1. Add Food" << endl;
        cout << "2. View Foods" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice: ";
    }
    // Get food name from admin
    string getFoodName()
    {
        string name;
        cout << "\nEnter Food Name: ";
        getline(cin, name);

        return name;
    }
    // Get food price from admin
    double getFoodPrice()
    {
        double price;
        cout << "Enter Food Price: ";
        cin >> price;

        return price;
    }
    // Display success message
    void showSuccessMessage()
    {
        cout << "\nFood added successfully!" << endl;
    }
    // Display exit message
    void showExitMessage()
    {
        cout << "\nThank you for using Cloud Bite!" << endl;
    }
};
#endif
