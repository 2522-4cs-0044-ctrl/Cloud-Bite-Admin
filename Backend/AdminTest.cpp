
#include <iostream>
#include "Models/Admin.h"

using namespace std;

// Main function for testing inheritance and polymorphism
int main()
{
    // Create Admin object
    Admin admin("Mahkan", "admin@cloudbite.com");

    // Create parent class pointer
    User* userPointer = &admin;

    // Call overridden function using parent pointer
    userPointer->displayRole();

    return 0;
}
