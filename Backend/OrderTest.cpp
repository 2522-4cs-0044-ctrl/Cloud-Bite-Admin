#include <iostream>
#include "Models/Order.h"
using namespace std;
// Main function to test Order class
int main()
{
    cout << "===== CLOUD BITE ORDER TEST =====" << endl;
    // Create first Order object
    Order order1(101, "Ali", "Chicken Burger", 2, 1000, "Pending");
    // Display first order
    order1.displayOrder();
    // Update order status
    cout << "\n===== UPDATING ORDER STATUS =====" << endl;
    order1.setOrderStatus("Preparing");
    // Display updated status
    cout << "New Order Status: "<< order1.getOrderStatus() << endl;
    // Test invalid order using exception handling
    cout << "\n===== INVALID ORDER TEST =====" << endl;
    try
    {
        // Order with invalid quantity
        Order order2(102, "Ahmed", "Pizza", 0, 1500, "Pending");
    }
    catch (const exception& error)
    {
        // Display exception message
        cout << "Error: " << error.what() << endl;
    }

    return 0;
}
