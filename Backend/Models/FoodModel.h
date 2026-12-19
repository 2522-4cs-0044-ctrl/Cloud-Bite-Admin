#ifndef FOODMODEL_H
#define FOODMODEL_H
#include <iostream>
#include <vector>
#include <fstream>      // File read and write ke liye
#include <sstream>      // File data ko separate karne ke liye
#include "Food.h"
using namespace std;
// FoodModel manages food records and file handling
class FoodModel
{
private:
    vector<Food> foods;              // Store multiple Food objects

public:

    // Constructor loads saved food records from file
    FoodModel()
    {
        loadFromFile();
    }

    // Add a new food item
    void addFood(const Food& food)
    {
        foods.push_back(food);       // Add food to vector
        saveToFile();                // Save updated list in file
    }

    // Display all available food items
    void viewFoods()
    {
        // Check whether food list is empty
        if (foods.empty())
        {
            cout << "\nNo food items available!" << endl;
            return;
        }

        // Display all food records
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
        // Check whether selected index is valid
        if (index < 0 || index >= static_cast<int>(foods.size()))
        {
            return false;
        }

        // Update food details
        foods[index].setName(newName);
        foods[index].setPrice(newPrice);

        saveToFile();                // Save updated records

        return true;
    }

    // Delete an existing food item
    bool deleteFood(int index)
    {
        // Check whether selected index is valid
        if (index < 0 || index >= static_cast<int>(foods.size()))
        {
            return false;
        }

        // Remove selected food item
        foods.erase(foods.begin() + index);

        saveToFile();                // Save remaining records

        return true;
    }

    // Return total number of food items
    int getFoodCount()
    {
        return static_cast<int>(foods.size());
    }

    // Save all food records into food.txt
    void saveToFile()
    {
        // Open file in output mode
        ofstream file("food.txt");

        // Check whether file opened successfully
        if (!file.is_open())
        {
            cout << "\nError: Unable to save food records!" << endl;
            return;
        }

        // Write every food record into file
        for (size_t i = 0; i < foods.size(); i++)
        {
            file << foods[i].getname() << "|"
                 << foods[i].getprice() << endl;
        }

        // Close the file
        file.close();
    }

    // Load previously saved food records from food.txt
    void loadFromFile()
    {
        // Open file in input mode
        ifstream file("food.txt");

        // If file does not exist, start with an empty list
        if (!file.is_open())
        {
            return;
        }

        string line;                 // Store one line from file

        // Read file line by line
        while (getline(file, line))
        {
            stringstream ss(line);   // Separate food details

            string name;             // Store food name
            string priceText;        // Store price as text

            // Extract name and price using | separator
            if (getline(ss, name, '|') && getline(ss, priceText))
            {
                try
                {
                    // Convert price text into double
                    double price = stod(priceText);

                    // Create food object and add it to vector
                    foods.push_back(Food(name, price));
                }
                catch (...)
                {
                    // Skip invalid records
                    cout << "\nInvalid food record found in file!" << endl;
                }
            }
        }

        // Close the file
        file.close();
    }
};

#endif
