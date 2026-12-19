
#ifndef FOODMODEL_H
#define FOODMODEL_H

#include <iostream>                  // Input and output library
#include <vector>                    // Store multiple food objects
#include "Food.h"                    // Include Food class

using namespace std;                 // Use standard namespace

// FoodModel manages all food records
class FoodModel
{
private:

    vector<Food> foods;               // Store multiple Food objects

public:

    // Add a new food item
    void addFood(const Food& food)
    {
        foods.push_back(food);        // Add food to vector
    }

    // Display all available food items
    void viewFoods()
    {
        // Check whether the food list is empty
        if (foods.empty())
        {
            cout << "\nNo food items available!" << endl;
            return;                   // Stop function
        }

        // Loop through all food records
        for (size_t i = 0; i < foods.size(); i++)
        {
            cout << "\nFood Number: " << i + 1 << endl;
            cout << "Food Name: " << foods[i].getname() << endl;
            cout << "Food Price: " << foods[i].getprice() << endl;
        }
    }

    // Update an existing food item
    bool updateFood(int index, string newName, double newPrice)
    {
        // Check whether the index is valid
        if (index < 0 || index >= static_cast<int>(foods.size()))
        {
            return false;             // Food not found
        }

        // Update food name
        foods[index].setName(newName);

        // Update food price
        foods[index].setPrice(newPrice);

        return true;                  // Update successful
    }

    // Delete an existing food item
    bool deleteFood(int index)
    {
        // Check whether the selected index is valid
        if (index < 0 || index >= static_cast<int>(foods.size()))
        {
            return false;             // Return false if invalid
        }

        // Remove selected food from vector
        foods.erase(foods.begin() + index);

        return true;                  // Return true if deletion succeeds
    }

    // Return total number of food items
    int getFoodCount()
    {
        return static_cast<int>(foods.size());
    }

};

#endif

