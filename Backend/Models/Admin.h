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
        adminCount++; // Increase Admin count
        cout << "Admin Constructor Called: " << name << endl;
    }

    // Second constructor: Admin name only
    Admin(string adminName)
        : Admin(adminName, "not-provided@cloudbite.com")
    {
        // Calls the first constructor
    }

    // Destructor: Called automatically when object is destroyed
    ~Admin()
    {
        cout << "Admin Destructor Called: " << name << endl;
        adminCount--; // Decrease Admin count
    }

    // Static member function
    static int getAdminCount()
    {
        return adminCount;
    }

    // Override parent class function
    void displayRole() override
    {
        cout << "\n===== ADMIN INFORMATION =====" << endl;
        cout << "Admin Name: " << name << endl;
        cout << "Admin Email: " << email << endl;
        cout << "Role: Administrator" << endl;
    }
};

// Define and initialize static data member
int Admin::adminCount = 0;

#endif
