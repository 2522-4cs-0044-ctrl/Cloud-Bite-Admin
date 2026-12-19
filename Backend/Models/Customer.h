#ifndef CUSTOMER_H
#define CUSTOMER_H
#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;
// Customer Model class
class Customer
{
private:
    // Private data members (Data Hiding)
    int customerID;
    string name;
    string email;
    string phone;
    string address;
public:
    // Default constructor
    Customer()
    {
        customerID = 0;
        name = "";
        email = "";
        phone = "";
        address = "";
    }
    // Parameterized constructor
    Customer(int id, string n, string e,
             string p, string a)
    {
        setCustomerID(id);
        setName(n);
        setEmail(e);
        setPhone(p);
        setAddress(a);
    }
    // Set customer ID
    void setCustomerID(int id)
    {
        if (id <= 0)
            throw invalid_argument("Customer ID must be positive!");
        customerID = id;
    }
    // Set customer name
    void setName(string n)
    {
        if (n.empty())
            throw invalid_argument("Customer name cannot be empty!");

        name = n;
    }
    // Set customer email
    void setEmail(string e)
    {
        if (e.empty())
            throw invalid_argument("Email cannot be empty!");

        email = e;
    }
    // Set customer phone
    void setPhone(string p)
    {
        if (p.empty())
            throw invalid_argument("Phone cannot be empty!");
        phone = p;
    }

    // Set customer address
    void setAddress(string a)
    {
        if (a.empty())
            throw invalid_argument("Address cannot be empty!");

        address = a;
    }

    // Get customer ID
    int getCustomerID()
    {
        return customerID;
    }

    // Get customer name
    string getName()
    {
        return name;
    }

    // Get customer email
    string getEmail()
    {
        return email;
    }

    // Get customer phone
    string getPhone()
    {
        return phone;
    }

    // Get customer address
    string getAddress()
    {
        return address;
    }
};

#endif
