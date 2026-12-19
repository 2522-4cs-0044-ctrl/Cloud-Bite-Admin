#include <iostream>
#include "Models/Admin.h"
using namespace std;
// Main function to test Admin exception handling
int main()
{
    cout << "===== CLOUD BITE ADMIN EXCEPTION TEST =====" << endl;
    // Test 1: Valid Admin information
    try
    {
        // Create Admin with valid information
        Admin admin1("Mahkan", "admin1@cloudbite.com");

        // Display Admin information
        admin1.displayRole();
    }
    catch (const exception& error)
    {
        // Display error message
        cout << "Error: " << error.what() << endl;
    }

    // Test 2: Empty Admin name
    try
    {
        // This should generate an exception
        Admin admin2("", "admin2@cloudbite.com");
    }
    catch (const exception& error)
    {
        // Handle invalid name error
        cout << "\nName Error: " << error.what() << endl;
    }

    // Test 3: Invalid Admin email
    try
    {
        // This should generate an exception
        Admin admin3("Muqaddas", "invalid-email");
    }
    catch (const exception& error)
    {
        // Handle invalid email error
        cout << "\nEmail Error: " << error.what() << endl;
    }

    // Display total successfully created Admin objects
    cout << "\nTotal Valid Admins: " << Admin::getAdminCount() << endl;

    return 0;
}
