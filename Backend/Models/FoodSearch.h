
#ifndef FOODSEARCH_H
#define FOODSEARCH_H

#include <iostream>
#include <string>
#include <vector>
#include "Food.h"

using namespace std;

// FoodSearch class handles food searching
class FoodSearch
{
public:

    // Search food by its name
    void searchFood(const vector<Food>& foods, string name)
    {
        bool found = false;

        cout << "\n===== FOOD SEARCH RESULT =====" << endl;

        for (size_t i = 0; i < foods.size(); i++)
        {
            if (foods[i].getname() == name)
            {
                cout << "Food Name: " << foods[i].getname() << endl;
                cout << "Food Price: " << foods[i].getprice() << endl;

                found = true;
            }
        }

        if (!found)
        {
            cout << "Food not found!" << endl;
        }
    }

    // Overloaded function: Search food by its price
    void searchFood(const vector<Food>& foods, double price)
    {
        bool found = false;

        cout << "\n===== FOOD SEARCH RESULT =====" << endl;

        for (size_t i = 0; i < foods.size(); i++)
        {
            if (foods[i].getprice() == price)
            {
                cout << "Food Name: " << foods[i].getname() << endl;
                cout << "Food Price: " << foods[i].getprice() << endl;

                found = true;
            }
        }

        if (!found)
        {
            cout << "Food not found!" << endl;
        }
    }
};

#endif
