#ifndef FOOD_H
#define FOOD_H

#include <iostream>
#include <string>

using namespace std;

// Food class represents one food item
class Food
{
private:
    string name;                 // Store food name
    double price;                // Store food price

public:

    // Default constructor
    Food()
    {
        name = "unknown";        // Set default name
        price = 0.0;             // Set default price
    }

    // Parameterized constructor
    Food(string Foodname, double Foodprice)
    {
        name = Foodname;         // Assign food name
        price = Foodprice;       // Assign food price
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
        name = newName;
    }

    // Setter updates food price
    void setPrice(double newPrice)
    {
        price = newPrice;
    }
};

#endif
