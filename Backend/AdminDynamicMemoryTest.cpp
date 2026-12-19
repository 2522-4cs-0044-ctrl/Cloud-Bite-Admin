#include <iostream>
#include "Models/Admin.h"
using namespace std;
// Main function to test dynamic memory allocation
int main()
{
    cout << "===== CLOUD BITE DYNAMIC MEMORY TEST =====" << endl;
    // Allocate memory dynamically for Admin object
    Admin* adminPointer = new Admin("Mahkan", "admin1@cloudbite.com");

    // Display Admin information using pointer
    adminPointer->displayRole();

    // Display current Admin count
    cout << "\nTotal Admins: " << Admin::getAdminCount() << endl;

    // Release dynamically allocated memory
    delete adminPointer;

    // Set pointer to NULL after deletion
    adminPointer = nullptr;

    // Display Admin count after deletion
    cout << "\nTotal Admins After Deletion: "
         << Admin::getAdminCount() << endl;

    return 0;
}
