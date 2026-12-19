
#ifndef FOOD_H
#define FOOD_H

#include <iostream>
#include <string>
#include <stdexcept>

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
        name = "unknown";
        price = 0.0;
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

        name = Foodname;
        price = Foodprice;
    }

    // Getter returns food name
    string getname() const
    {
        return name;
    }

    // Getter returns food price
    double getprice() const
    {
        return price;
    }

    // Setter updates food name
    void setName(string newName)
    {
        if (newName.empty())
        {
            throw invalid_argument("Food name cannot be empty!");
        }

        name = newName;
    }

    // Setter updates food price
    void setPrice(double newPrice)
    {
        if (newPrice < 0)
        {
            throw invalid_argument("Food price cannot be negative!");
        }

        price = newPrice;
    }

    // Overload == operator to compare two food names
    bool operator==(const Food& other) const
    {
        return name == other.name;
    }
};

#endif
