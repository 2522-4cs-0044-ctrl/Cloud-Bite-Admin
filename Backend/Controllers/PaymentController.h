#ifndef PAYMENT_CONTROLLER_H
#define PAYMENT_CONTROLLER_H
#include "../Models/PaymentModel.h"
#include "../Views/PaymentView.h"
#include <iostream>
#include <string>
using namespace std;
// Controller connects Payment Model and Payment View
class PaymentController
{
private:
    // Model handles payment data and file operations
    PaymentModel model;
    // View displays payment information
    PaymentView view;
public:
    // Display all payments
    void showAllPayments()
    {
        view.displayHeader();
        view.displayAllPayments(model.getAllPayments());
        view.displayPaymentCount(model.getPaymentCount());
    }
    // Add a new payment
    void addPayment(Payment payment)
    {
        try
        {
            if (model.addPayment(payment))
            {
                view.displayMessage("Payment Added Successfully!");
            }
            else
            {
                view.displayMessage("Payment ID Already Exists!");
            }
        }
        catch (exception& e)
        {
            view.displayMessage(e.what());
        }
    }

    // Search payment using payment ID
    void searchPayment(int id)
    {
        Payment* payment = model.searchPayment(id);

        if (payment != nullptr)
        {
            view.displayHeader();
            view.displayPayment(*payment);
        }
        else
        {
            view.displayMessage("Payment Not Found!");
        }
    }

    // Update payment status
    void updatePaymentStatus(int id, string newStatus)
    {
        try
        {
            if (model.updatePaymentStatus(id, newStatus))
            {
                view.displayMessage("Payment Status Updated Successfully!");
            }
            else
            {
                view.displayMessage("Payment Not Found!");
            }
        }
        catch (exception& e)
        {
            view.displayMessage(e.what());
        }
    }

    // Delete payment
    void deletePayment(int id)
    {
        if (model.deletePayment(id))
        {
            view.displayMessage("Payment Deleted Successfully!");
        }
        else
        {
            view.displayMessage("Payment Not Found!");
        }
    }
};

#endif
