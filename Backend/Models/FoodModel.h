#ifndef FOODMODEL_H
#define FOODMODEL_H

#include <iostream>
#include <vector>
#include "Food.h"

using namespace std;

// FoodModel manages all food records
class FoodModel
{
private:
    vector<Food> foods;          // Store multiple food objects

public:

    // Add a new food item
    void addFood(const Food& food)
    {
        foods.push_back(food);   // Add food to vector
    }

    // Display all food items
    void viewFoods()
    {
        // Check whether food list is empty
        if (foods.empty())
        {
            cout << "\nNo food items available!" << endl;
            return;
        }

        // Loop through all food records
        for (size_t i = 0; i < foods.size(); i++)
        {
            cout << "\nFood Number: " << i + 1 << endl;
            cout << "Food Name: " << foods[i].getname() << endl;
            cout << "Food Price: " << foods[i].getprice() << endl;
        }
    }

    // Return total number of food items
    int getFoodCount()
    {
        return static_cast<int>(foods.size());
    }
};

#endif
