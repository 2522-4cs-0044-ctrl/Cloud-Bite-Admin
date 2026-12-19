#include <iostream>
#include "Models/OrderModel.h"
using namespace std;
// Main function to test OrderModel
int main()
{
    cout << "===== CLOUD BITE ORDER MODEL TEST =====" << endl;
    // Create OrderModel object
    OrderModel orderModel;
    // Create first order
    Order order1(101, "Ali", "Chicken Burger", 2, 1000, "Pending");
    // Create second order
    Order order2(102, "Ahmed", "Pizza", 1, 1500, "Pending");
    // Add orders to model
    cout << "\n===== ADDING ORDERS =====" << endl;
    orderModel.addOrder(order1);
    orderModel.addOrder(order2);
    // Display all orders
    cout << "\n===== VIEWING ORDERS =====" << endl;
    orderModel.viewOrders();
    // Update first order status
    cout << "\n===== UPDATING ORDER =====" << endl;
    orderModel.updateOrderStatus(101, "Preparing");
    // Display updated orders
    orderModel.viewOrders();
    // Display total order count
    cout << "\nTotal Orders: " << orderModel.getOrderCount() << endl;
    return 0;
}
