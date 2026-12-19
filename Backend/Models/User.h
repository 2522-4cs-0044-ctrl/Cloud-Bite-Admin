
#ifndef USER_H
#define USER_H

#include <iostream>
#include <string>

using namespace std;

// User is the abstract parent class
class User
{
protected:

    string name;                  // Store user name
    string email;                 // Store user email

public:

    // Parameterized constructor
    User(string userName, string userEmail)
    {
        name = userName;          // Assign user name
        email = userEmail;        // Assign user email
    }

    // Virtual function for displaying user role
    virtual void displayRole() = 0;

    // Virtual destructor
    virtual ~User()
    {
    }
};

#endif
