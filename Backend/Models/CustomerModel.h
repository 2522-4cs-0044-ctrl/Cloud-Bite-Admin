#ifndef CUSTOMER_MODEL_H
#define CUSTOMER_MODEL_H
#include "Customer.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
using namespace std;
// Model class manages customer records
class CustomerModel
{
private:
    // STL vector stores customer objects
    vector<Customer> customers;
    // File handling: Save customers into file
    void saveToFile()
    {
        ofstream file("customers.txt");

        if (!file.is_open())
            throw runtime_error("Unable to open customers file!");

        // Write every customer record
        for (int i = 0; i < customers.size(); i++)
        {
            file << customers[i].getCustomerID() << "|"
                 << customers[i].getName() << "|"
                 << customers[i].getEmail() << "|"
                 << customers[i].getPhone() << "|"
                 << customers[i].getAddress() << endl;
        }

        file.close();
    }

    // File handling: Load customers from file
    void loadFromFile()
    {
        ifstream file("customers.txt");

        if (!file.is_open())
            return;

        string line;

        while (getline(file, line))
        {
            stringstream ss(line);

            string id, name, email, phone, address;

            getline(ss, id, '|');
            getline(ss, name, '|');
            getline(ss, email, '|');
            getline(ss, phone, '|');
            getline(ss, address, '|');

            try
            {
                if (!id.empty() && !name.empty() &&
                    !email.empty() && !phone.empty() &&
                    !address.empty())
                {
                    Customer customer(
                        stoi(id), name, email, phone, address
                    );

                    customers.push_back(customer);
                }
            }
            catch (...)
            {
                cout << "Invalid customer record skipped!" << endl;
            }
        }

        file.close();
    }

public:

    // Constructor loads saved customer records
    CustomerModel()
    {
        loadFromFile();
    }

    // Add a new customer
    bool addCustomer(Customer customer)
    {
        // Check duplicate customer ID
        for (int i = 0; i < customers.size(); i++)
        {
            if (customers[i].getCustomerID() ==
                customer.getCustomerID())
            {
                return false;
            }
        }

        customers.push_back(customer);
        saveToFile();

        return true;
    }

    // Return all customers
    vector<Customer> getAllCustomers()
    {
        return customers;
    }

    // Search customer by ID
    Customer* searchCustomer(int id)
    {
        for (int i = 0; i < customers.size(); i++)
        {
            if (customers[i].getCustomerID() == id)
            {
                return &customers[i];
            }
        }

        return nullptr;
    }

    // Update existing customer
    bool updateCustomer(int id, Customer updatedCustomer)
    {
        for (int i = 0; i < customers.size(); i++)
        {
            if (customers[i].getCustomerID() == id)
            {
                customers[i] = updatedCustomer;
                saveToFile();

                return true;
            }
        }

        return false;
    }

    // Delete customer by ID
    bool deleteCustomer(int id)
    {
        for (int i = 0; i < customers.size(); i++)
        {
            if (customers[i].getCustomerID() == id)
            {
                customers.erase(customers.begin() + i);
                saveToFile();

                return true;
            }
        }

        return false;
    }

    // Return total customer count
    int getCustomerCount()
    {
        return customers.size();
    }
};

#endif
