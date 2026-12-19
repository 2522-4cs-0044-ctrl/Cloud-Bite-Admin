#include <iostream>
#include "Controllers/OrderController.h"
using namespace std;
// Main function to test OrderController
int main()
{
    cout << "===== CLOUD BITE ORDER CONTROLLER TEST =====" << endl;
    // Create OrderModel object
    OrderModel orderModel;
    // Connect Controller with Model
    OrderController orderController(orderModel);
    // Add first order through Controller
    cout << "\n===== ADDING ORDERS =====" << endl;
    orderController.addOrder(
        101, "Ali", "Chicken Burger", 2, 1000, "Pending"
    );
    // Add second order through Controller
    orderController.addOrder(
        102, "Ahmed", "Pizza", 1, 1500, "Pending"
    );

    // Display all orders through Controller
    cout << "\n===== VIEWING ORDERS =====" << endl;
    orderController.viewOrders();
    // Update order status through Controller
    cout << "\n===== UPDATING ORDER STATUS =====" << endl;
    orderController.updateOrderStatus(101, "Preparing");
    // Display updated orders
    cout << "\n===== UPDATED ORDERS =====" << endl;
    orderController.viewOrders();
    // Test invalid order
    cout << "\n===== INVALID ORDER TEST =====" << endl;
    orderController.addOrder(
        103, "Sara", "Pizza", 0, 1500, "Pending"
    );
    // Display total order count
    cout << "\nTotal Orders: "<< orderController.getOrderCount() << endl;
    return 0;
}
