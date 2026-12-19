#ifndef ORDER_CONTROLLER_H
#define ORDER_CONTROLLER_H
#include <iostream>
#include <string>
#include "../Models/OrderModel.h"
using namespace std;
// OrderController connects the Order Model with the View
class OrderController
{
private:
    // Model object to manage orders
    OrderModel& model;
public:

    // Constructor receives the OrderModel object
    OrderController(OrderModel& orderModel)
        : model(orderModel)
    {
    }

    // Controller function to add a new order
    void addOrder(int id, string customer, string food,
                  int quantity, double amount, string status)
    {
        try
        {
            // Create a new Order object
            Order newOrder(id, customer, food,
                           quantity, amount, status);

            // Send order to the Model
            model.addOrder(newOrder);
        }
        catch (const exception& error)
        {
            // Handle invalid order information
            cout << "Error adding order: "
                 << error.what() << endl;
        }
    }

    // Controller function to display all orders
    void viewOrders()
    {
        // Ask Model to display orders
        model.viewOrders();
    }

    // Controller function to update order status
    void updateOrderStatus(int id, string newStatus)
    {
        try
        {
            // Ask Model to update the order
            model.updateOrderStatus(id, newStatus);
        }
        catch (const exception& error)
        {
            // Handle update errors
            cout << "Error updating order: "
                 << error.what() << endl;
        }
    }

    // Controller function to get total orders
    int getOrderCount() const
    {
        return model.getOrderCount();
    }
};

#endif
