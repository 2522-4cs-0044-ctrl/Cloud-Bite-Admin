
#ifndef ADMIN_H
#define ADMIN_H

#include <iostream>
#include "User.h"

using namespace std;

// Admin class inherits from User class
class Admin : public User
{
public:

    // Parameterized constructor
    Admin(string adminName, string adminEmail)
        : User(adminName, adminEmail)
    {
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

#endif

