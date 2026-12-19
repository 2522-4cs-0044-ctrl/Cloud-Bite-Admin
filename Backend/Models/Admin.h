#ifndef ADMIN_H
#define ADMIN_H
#include <iostream>
#include "User.h"
using namespace std;
// Admin class inherits from User class
class Admin : public User
{
private:

    // Static data member shared by all Admin objects
    static int adminCount;

public:

    // First constructor: Admin name and email
    Admin(string adminName, string adminEmail)
        : User(adminName, adminEmail)
    {
        adminCount++;       // Increase Admin count
    }

    // Second constructor: Admin name only
    Admin(string adminName)
        : Admin(adminName, "not-provided@cloudbite.com")
    {
        // Call first constructor with a default email
    }

    // Static member function
    static int getAdminCount()
    {
        return adminCount;  // Return total Admin objects
    }

    // Override parent class function
    void displayRole() override
    {
        cout << "\n===== ADMIN INFORMATION =====" << endl;

        // Display inherited user information
        cout << "Admin Name: " << name << endl;
        cout << "Admin Email: " << email << endl;

        // Display admin role
        cout << "Role: Administrator" << endl;
    }
};

// Define and initialize static data member
int Admin::adminCount = 0;

#endif
