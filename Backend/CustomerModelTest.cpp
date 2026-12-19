#include <iostream>
#include "Models/CustomerModel.h"
using namespace std;
int main()
{
    try
    {
        // Create Customer Model object
        CustomerModel model;
        cout << "===== CLOUD BITE CUSTOMER MODEL TEST =====" << endl;
        // Add customer
        Customer customer1(
            901,
            "Ali Khan",
            "ali@gmail.com",
            "03001234567",
            "Karachi"
        );
        if (model.addCustomer(customer1))
            cout << "\nCustomer Added Successfully!" << endl;
        else
            cout << "\nCustomer ID Already Exists!" << endl;
        // Display total customers
        cout << "\nTotal Customers: " << model.getCustomerCount() << endl;

        // Search customer
        Customer* found = model.searchCustomer(901);

        if (found != nullptr)
        {
            cout << "\n===== CUSTOMER FOUND =====" << endl;
            cout << "Name: " << found->getName() << endl;
            cout << "Email: " << found->getEmail() << endl;
            cout << "Phone: " << found->getPhone() << endl;
            cout << "Address: " << found->getAddress() << endl;
        }

        // Update customer
        Customer updatedCustomer(
            901,
            "Ali Ahmed",
            "ali.ahmed@gmail.com",
            "03111234567",
            "Hyderabad"
        );

        if (model.updateCustomer(901, updatedCustomer))
            cout << "\nCustomer Updated Successfully!" << endl;

        // Delete customer
        if (model.deleteCustomer(901))
            cout << "\nCustomer Deleted Successfully!" << endl;

        // Final customer count
        cout << "\nFinal Customer Count: "
             << model.getCustomerCount() << endl;
    }
    catch (exception& e)
    {
        cout << "\nError: " << e.what() << endl;
    }

    return 0;
}
