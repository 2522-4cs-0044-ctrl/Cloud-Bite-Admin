#ifndef CUSTOMER_CONTROLLER_H
#define CUSTOMER_CONTROLLER_H
#include "../Models/CustomerModel.h"
#include "../Views/CustomerView.h"
// Controller connects Customer Model and View
class CustomerController
{
private:
    // Model object
    CustomerModel model;
    // View object
    CustomerView view;
public:
    // Display all customers
    void showAllCustomers()
    {
        view.displayHeader();
        view.displayAllCustomers(model.getAllCustomers());
        view.displayCustomerCount(model.getCustomerCount());
    }
    // Add a new customer
    void addCustomer(Customer customer)
    {
        if (model.addCustomer(customer))
            view.displayMessage("Customer Added Successfully!");
        else
            view.displayMessage("Customer ID Already Exists!");
    }
    // Search customer
    void searchCustomer(int id)
    {
        Customer* customer = model.searchCustomer(id);

        if (customer != nullptr)
        {
            view.displayMessage("Customer Found!");
            view.displayCustomer(*customer);
        }
        else
        {
            view.displayMessage("Customer Not Found!");
        }
    }
    // Update customer
    void updateCustomer(int id, Customer customer)
    {
        if (model.updateCustomer(id, customer))
            view.displayMessage("Customer Updated Successfully!");
        else
            view.displayMessage("Customer Not Found!");
    }
    // Delete customer
    void deleteCustomer(int id)
    {
        if (model.deleteCustomer(id))
            view.displayMessage("Customer Deleted Successfully!");
        else
            view.displayMessage("Customer Not Found!");
    }
};

#endif
