#ifndef ADMIN_H
#define ADMIN_H
#include <iostream>
#include <stdexcept>
#include "User.h"
using namespace std;
// Admin class inherits from User class
class Admin : public User
{
private:

    // Static data member shared by all Admin objects
    static int adminCount;

public:

    // Parameterized constructor with exception handling
    Admin(string adminName, string adminEmail)
        : User(adminName, adminEmail)
    {
        // Check whether Admin name is empty
        if (adminName.empty())
        {
            throw invalid_argument("Admin name cannot be empty!");
        }

        // Check whether Admin email is empty
        if (adminEmail.empty())
        {
            throw invalid_argument("Admin email cannot be empty!");
        }

        // Check whether email contains @ symbol
        if (adminEmail.find('@') == string::npos)
        {
            throw invalid_argument("Invalid Admin email!");
        }

        // Increase count only after successful validation
        adminCount++;

        cout << "Admin Constructor Called: " << name << endl;
    }

    // Constructor overloading: Admin name only
    Admin(string adminName)
        : Admin(adminName, "not-provided@cloudbite.com")
    {
        // Calls parameterized constructor
    }

    // Destructor
    ~Admin()
    {
        cout << "Admin Destructor Called: " << name << endl;
        adminCount--;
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

// Initialize static data member
int Admin::adminCount = 0;

#endif
