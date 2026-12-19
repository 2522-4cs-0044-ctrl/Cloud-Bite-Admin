#ifndef CUSTOMER_VIEW_H
#define CUSTOMER_VIEW_H
#include <iostream>
#include "../Models/Customer.h"
#include <vector>
using namespace std;

// View class displays customer information
class CustomerView
{
public:

    // Display page heading
    void displayHeader()
    {
        cout << "\n====================================" << endl;
        cout << "       CLOUD BITE CUSTOMER MANAGEMENT" << endl;
        cout << "====================================" << endl;
    }

    // Display one customer
    void displayCustomer(Customer customer)
    {
        cout << "\nCustomer ID: " << customer.getCustomerID() << endl;
        cout << "Name: " << customer.getName() << endl;
        cout << "Email: " << customer.getEmail() << endl;
        cout << "Phone: " << customer.getPhone() << endl;
        cout << "Address: " << customer.getAddress() << endl;
        cout << "------------------------------------" << endl;
    }

    // Display all customers
    void displayAllCustomers(vector<Customer> customers)
    {
        cout << "\n========== ALL CUSTOMERS ==========" << endl;

        if (customers.empty())
        {
            cout << "No customers found!" << endl;
            return;
        }

        for (int i = 0; i < customers.size(); i++)
        {
            displayCustomer(customers[i]);
        }
    }

    // Display total customer count
    void displayCustomerCount(int count)
    {
        cout << "\nTotal Customers: " << count << endl;
    }

    // Display operation message
    void displayMessage(string message)
    {
        cout << "\n" << message << endl;
    }
};

#endif
