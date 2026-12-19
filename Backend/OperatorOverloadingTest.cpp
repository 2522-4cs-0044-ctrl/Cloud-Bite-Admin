
#include <iostream>
#include "Models/Food.h"

using namespace std;

// Main function for testing operator overloading
int main()
{
    // Create first food object
    Food food1("Burger", 500);

    // Create second food object with same name
    Food food2("Burger", 700);

    // Create third food object with different name
    Food food3("Pizza", 1200);

    // Compare first and second food objects
    if (food1 == food2)
    {
        cout << "Food 1 and Food 2 have the same name." << endl;
    }
    else
    {
        cout << "Food 1 and Food 2 have different names." << endl;
    }

    // Compare first and third food objects
    if (food1 == food3)
    {
        cout << "Food 1 and Food 3 have the same name." << endl;
    }
    else
    {
        cout << "Food 1 and Food 3 have different names." << endl;
    }

    return 0;
}
