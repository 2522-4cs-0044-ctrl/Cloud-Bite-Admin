#include <iostream>
#include "Models/Admin.h"
using namespace std;
// Main function for testing constructor overloading
int main()
{
    cout << "===== CLOUD BITE ADMIN MANAGEMENT =====" << endl;

    // Create Admin using name and email constructor
    Admin admin1("Mahkan", "admin1@cloudbite.com");

    // Create Admin using name only constructor
    Admin admin2("Muqaddas");

    // Create Admin using name and email constructor
    Admin admin3("Sumrah Khan", "admin3@cloudbite.com");

    // Display first Admin information
    admin1.displayRole();

    // Display second Admin information
    admin2.displayRole();

    // Display third Admin information
    admin3.displayRole();

    // Display total Admin count
    cout << "\nTotal Admins: " << Admin::getAdminCount() << endl;

    return 0;
}
