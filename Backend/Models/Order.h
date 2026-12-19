#ifndef ORDER_H
#define ORDER_H
#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;
// Order class represents one customer order
class Order
{
private:
    // Private data members for data hiding
    int orderId;
    string customerName;
    string foodName;
    int quantity;
    double totalAmount;
    string orderStatus;
public:
    // Parameterized constructor
    Order(int id, string customer, string food,
          int qty, double amount, string status)
    {
        // Validate order ID
        if (id <= 0)
        {
            throw invalid_argument("Order ID must be positive!");
        }

        // Validate customer name
        if (customer.empty())
        {
            throw invalid_argument("Customer name cannot be empty!");
        }

        // Validate food name
        if (food.empty())
        {
            throw invalid_argument("Food name cannot be empty!");
        }

        // Validate quantity
        if (qty <= 0)
        {
            throw invalid_argument("Quantity must be greater than zero!");
        }

        // Validate total amount
        if (amount < 0)
        {
            throw invalid_argument("Amount cannot be negative!");
        }

        // Initialize order information
        orderId = id;
        customerName = customer;
        foodName = food;
        quantity = qty;
        totalAmount = amount;
        orderStatus = status;
    }

    // Getter for Order ID
    int getOrderId() const
    {
        return orderId;
    }

    // Getter for Customer Name
    string getCustomerName() const
    {
        return customerName;
    }

    // Getter for Food Name
    string getFoodName() const
    {
        return foodName;
    }

    // Getter for Quantity
    int getQuantity() const
    {
        return quantity;
    }

    // Getter for Total Amount
    double getTotalAmount() const
    {
        return totalAmount;
    }

    // Getter for Order Status
    string getOrderStatus() const
    {
        return orderStatus;
    }

    // Setter to update order status
    void setOrderStatus(string newStatus)
    {
        // Validate new status
        if (newStatus.empty())
        {
            throw invalid_argument("Order status cannot be empty!");
        }

        // Update order status
        orderStatus = newStatus;
    }

    // Display complete order information
    void displayOrder() const
    {
        cout << "\n===== ORDER INFORMATION =====" << endl;

        cout << "Order ID: " << orderId << endl;
        cout << "Customer Name: " << customerName << endl;
        cout << "Food Name: " << foodName << endl;
        cout << "Quantity: " << quantity << endl;
        cout << "Total Amount: PKR " << totalAmount << endl;
        cout << "Order Status: " << orderStatus << endl;
    }
};

#endif
