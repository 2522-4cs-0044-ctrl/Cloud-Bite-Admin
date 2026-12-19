
#ifndef FOOD_H
#define FOOD_H

#include <iostream>
#include <string>
#include <stdexcept>       // Exception handling ke liye

using namespace std;

// Food class represents one food item
class Food
{
private:

    string name;           // Store food name
    double price;          // Store food price

public:

    // Default constructor
    Food()
    {
        name = "unknown";  // Set default food name
        price = 0.0;       // Set default price
    }

    // Parameterized constructor
    Food(string Foodname, double Foodprice)
    {
        // Check whether food name is empty
        if (Foodname.empty())
        {
            throw invalid_argument("Food name cannot be empty!");
        }

        // Check whether food price is negative
        if (Foodprice < 0)
        {
            throw invalid_argument("Food price cannot be negative!");
        }

        name = Foodname;   // Assign food name
        price = Foodprice; // Assign food price
    }

    // Getter returns food name
    string getname()
    {
        return name;
    }

    // Getter returns food price
    double getprice()
    {
        return price;
    }

    // Setter updates food name
    void setName(string newName)
    {
        // Check whether new name is empty
        if (newName.empty())
        {
            throw invalid_argument("Food name cannot be empty!");
        }

        name = newName;    // Update food name
    }

    // Setter updates food price
    void setPrice(double newPrice)
    {
        // Check whether new price is negative
        if (newPrice < 0)
        {
            throw invalid_argument("Food price cannot be negative!");
        }

        price = newPrice;  // Update food price
    }
};

#endif
