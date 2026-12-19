#ifndef PAYMENT_VIEW_H
#define PAYMENT_VIEW_H
#include <iostream>
#include <vector>
#include "../Models/Payment.h"
using namespace std;
// View class displays payment information
class PaymentView
{
public:
    // Display payment management heading
    void displayHeader()
    {
        cout << "\n====================================" << endl;
        cout << "       CLOUD BITE PAYMENT MANAGEMENT" << endl;
        cout << "====================================" << endl;
    }
    // Display one payment record
    void displayPayment(Payment payment)
    {
        cout << "\nPayment ID: " << payment.getPaymentID() << endl;
        cout << "Order ID: " << payment.getOrderID() << endl;
        cout << "Customer Name: " << payment.getCustomerName() << endl;
        cout << "Amount: PKR " << payment.getAmount() << endl;
        cout << "Payment Method: " << payment.getPaymentMethod() << endl;
        cout << "Payment Status: " << payment.getPaymentStatus() << endl;
        cout << "------------------------------------" << endl;
    }
    // Display all payments
    void displayAllPayments(vector<Payment> payments)
    {
        cout << "\n========== ALL PAYMENTS ==========" << endl;

        if (payments.empty())
        {
            cout << "No payment records found!" << endl;
            return;
        }

        for (int i = 0; i < payments.size(); i++)
        {
            displayPayment(payments[i]);
        }
    }

    // Display total payments
    void displayPaymentCount(int count)
    {
        cout << "\nTotal Payments: " << count << endl;
    }

    // Display operation messages
    void displayMessage(string message)
    {
        cout << "\n" << message << endl;
    }
};

#endif
