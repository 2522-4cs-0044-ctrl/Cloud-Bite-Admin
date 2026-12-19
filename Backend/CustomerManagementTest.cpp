#include <iostream>
#include "Controllers/CustomerController.h"
using namespace std;
int main()
{
    try
    {
        // Create Customer Controller
        CustomerController controller;
        cout << "\n===== CLOUD BITE CUSTOMER MANAGEMENT =====" << endl;
        // Add customer
        Customer customer1(
            902,
            "Sara Ahmed",
            "sara@gmail.com",
            "03001234567",
            "Karachi"
        );
        controller.addCustomer(customer1);
        // Display all customers
        controller.showAllCustomers();
        // Search customer
        cout << "\n===== SEARCH CUSTOMER =====" << endl;
        controller.searchCustomer(902);
        // Update customer
        Customer updatedCustomer(
            902,
            "Sara Khan",
            "sara.khan@gmail.com",
            "03111234567",
            "Hyderabad"
        );
        controller.updateCustomer(902, updatedCustomer);
        // Display updated customer
        controller.searchCustomer(902);
        // Delete customer
        controller.deleteCustomer(902);
        // Display final customer list
        controller.showAllCustomers();
    }
    catch (exception& e)
    {
        cout << "\nError: " << e.what() << endl;
    }
    return 0;
}
