#include <iostream>
#include "Models/Food.h"
using namespace std;
int main()
{
    // Create food object using parameterized constructor
    Food food1("Chicken Biryani", 450);
    // Display original food details
    cout << "Before Update:" << endl;
    cout << "Food Name: " << food1.getname() << endl;
    cout << "Food Price: " << food1.getprice() << endl;
    // Update food name using setter
    food1.setName("Beef Biryani");
    // Update food price using setter
    food1.setPrice(550);
    // Display updated food details
    cout << "\nAfter Update:" << endl;
    cout << "Food Name: " << food1.getname() << endl;
    cout << "Food Price: " << food1.getprice() << endl;
    return 0;
}
