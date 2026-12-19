#ifndef ORDER_MODEL_H
#define ORDER_MODEL_H
#include <iostream>
#include <vector>
#include "Order.h"
using namespace std;
// OrderModel manages all customer orders
class OrderModel
{
private:

    // STL vector stores multiple Order objects
    vector<Order> orders;
public:
    // Add a new order
    void addOrder(const Order& newOrder)
    {
        orders.push_back(newOrder);
        cout << "\nOrder added successfully!" << endl;
    }
    // Display all orders
    void viewOrders() const
    {
        if (orders.empty())
        {
            cout << "\nNo orders available!" << endl;
            return;
        }
        cout << "\n===== ALL CUSTOMER ORDERS =====" << endl;
        // Display every order
        for (const Order& order : orders)
        {
            order.displayOrder();
        }
    }
    // Update order status using Order ID
    bool updateOrderStatus(int id, string newStatus)
    {
        // Search for the required order
        for (Order& order : orders)
        {
            if (order.getOrderId() == id)
            {
                // Update the order status
                order.setOrderStatus(newStatus);

                cout << "\nOrder status updated successfully!" << endl;

                return true;
            }
        }
        cout << "\nOrder not found!" << endl;
        return false;
    }
    // Return total number of orders
    int getOrderCount() const
    {
        return orders.size();
    }
};
#endif
