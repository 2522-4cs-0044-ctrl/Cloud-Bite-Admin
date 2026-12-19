#include <iostream>                       // Include input and output library
#include "Controllers/FoodController.h"   // Include FoodController
using namespace std;                      // Use standard C++ namespace
// Main function: Program execution starts here
int main()
{
    // Create FoodModel object to manage food records
    FoodModel model;
    // Create FoodView object to handle input and output
    FoodView view;
    // Create FoodController and connect Model with View
    FoodController controller(model, view);
    // Start the Cloud Bite food management system
    controller.run();
    // Return 0 to indicate successful program execution
    return 0;
}
