#include <iostream>
#include "Models/Admin.h"
using namespace std;

// Main function for testing Static Data Members
int main()
{
    cout << "===== CLOUD BITE ADMIN MANAGEMENT =====" << endl;

    // Display Admin count before creating objects
    cout << "\nTotal Admins Before Creation: "
         << Admin::getAdminCount() << endl;

    // Create first Admin object
    Admin admin1("Mahkan", "admin1@cloudbite.com");

    // Create second Admin object
    Admin admin2("Muqaddas", "admin2@cloudbite.com");

    // Create third Admin object
    Admin admin3("Sumrah Khan", "admin3@cloudbite.com");

    // Display first Admin information
    admin1.displayRole();

    // Display second Admin information
    admin2.displayRole();

    // Display third Admin information
    admin3.displayRole();

    // Display total number of Admin objects
    cout << "\n===== ADMIN COUNT =====" << endl;
    cout << "Total Admins: " << Admin::getAdminCount() << endl;

    return 0;
}
