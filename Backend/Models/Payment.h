#ifndef PAYMENT_H
#define PAYMENT_H
#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;
// Payment Model class
class Payment
{
private:
    // Private data members (Data Hiding)
    int paymentID;
    int orderID;
    string customerName;
    double amount;
    string paymentMethod;
    string paymentStatus;
public:
    // Default constructor
    Payment()
    {
        paymentID = 0;
        orderID = 0;
        customerName = "";
        amount = 0;
        paymentMethod = "";
        paymentStatus = "Pending";
    }
    // Parameterized constructor
    Payment(int pID, int oID, string name,
            double amt, string method, string status)
    {
        setPaymentID(pID);
        setOrderID(oID);
        setCustomerName(name);
        setAmount(amt);
        setPaymentMethod(method);
        setPaymentStatus(status);
    }
    // Set payment ID
    void setPaymentID(int id)
    {
        if (id <= 0)
            throw invalid_argument("Payment ID must be positive!");

        paymentID = id;
    }
    // Set order ID
    void setOrderID(int id)
    {
        if (id <= 0)
            throw invalid_argument("Order ID must be positive!");

        orderID = id;
    }
    // Set customer name
    void setCustomerName(string name)
    {
        if (name.empty())
            throw invalid_argument("Customer name cannot be empty!");

        customerName = name;
    }
    // Set payment amount
    void setAmount(double amt)
    {
        if (amt <= 0)
            throw invalid_argument("Payment amount must be positive!");

        amount = amt;
    }
    // Set payment method
    void setPaymentMethod(string method)
    {
        if (method.empty())
            throw invalid_argument("Payment method cannot be empty!");
        paymentMethod = method;
    }
    // Set payment status
    void setPaymentStatus(string status)
    {
        if (status != "Pending" &&
            status != "Paid" &&
            status != "Failed" &&
            status != "Refunded")
        {
            throw invalid_argument("Invalid payment status!");
        }
        paymentStatus = status;
    }
    // Get payment ID
    int getPaymentID()
    {
        return paymentID;
    }
    // Get order ID
    int getOrderID()
    {
        return orderID;
    }
    // Get customer name
    string getCustomerName()
    {
        return customerName;
    }
    // Get payment amount
    double getAmount()
    {
        return amount;
    }
    // Get payment method
    string getPaymentMethod()
    {
        return paymentMethod;
    }

    // Get payment status
    string getPaymentStatus()
    {
        return paymentStatus;
    }
};

#endif
