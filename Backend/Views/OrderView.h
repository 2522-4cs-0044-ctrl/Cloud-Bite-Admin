#ifndef ORDER_VIEW_H
#define ORDER_VIEW_H
#include <iostream>
#include <string>
using namespace std;
// OrderView handles user input and displays the order menu
class OrderView
{
public:

    // Display Order Management Menu
    void displayMenu()
    {
        cout << "\n===== CLOUD BITE ORDER MANAGEMENT =====" << endl;
        cout << "1. Add New Order" << endl;
        cout << "2. View All Orders" << endl;
        cout << "3. Update Order Status" << endl;
        cout << "4. View Total Orders" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice: ";
    }

    // Get new order information from Admin
    void getOrderInput(int& id, string& customer,
                       string& food, int& quantity,
                       double& amount, string& status)
    {
        cout << "\nEnter Order ID: ";
        cin >> id;

        // Clear input buffer
        cin.ignore(10000, '\n');

        cout << "Enter Customer Name: ";
        getline(cin, customer);

        cout << "Enter Food Name: ";
        getline(cin, food);

        cout << "Enter Quantity: ";
        cin >> quantity;

        cout << "Enter Total Amount: ";
        cin >> amount;

        // Clear input buffer
        cin.ignore(10000, '\n');

        cout << "Enter Order Status: ";
        getline(cin, status);
    }

    // Get Order ID for status update
    int getOrderId()
    {
        int id;

        cout << "\nEnter Order ID: ";
        cin >> id;

        return id;
    }

    // Get new status from Admin
    string getNewStatus()
    {
        string status;

        // Clear input buffer
        cin.ignore(10000, '\n');

        cout << "Enter New Order Status: ";
        getline(cin, status);

        return status;
    }

    // Display a simple message
    void displayMessage(string message)
    {
        cout << "\n" << message << endl;
    }
};

#endif
