
#include <iostream>
#include <vector>
#include "Models/FoodSearch.h"

using namespace std;

// Main function for testing function overloading
int main()
{
    // Create food list
    vector<Food> foods;

    // Add sample food records
    foods.push_back(Food("Burger", 500));
    foods.push_back(Food("Pizza", 1200));
    foods.push_back(Food("Sandwich", 300));

    // Create FoodSearch object
    FoodSearch search;

    // Search food by name
    search.searchFood(foods, string("Burger"));

    // Search food by price
    search.searchFood(foods, 1200.0);

    return 0;
}
