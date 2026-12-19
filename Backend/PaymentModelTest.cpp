#include <iostream>
#include "Models/PaymentModel.h"
using namespace std;
int main()
{
    try
    {
        // Create Payment Model object
        PaymentModel model;
        cout << "===== CLOUD BITE PAYMENT MODEL TEST =====" << endl;
        // Create payment
        Payment payment1(
            1001,
            101,
            "Ali Khan",
            1500,
            "JazzCash",
            "Pending"
        );

        // Add payment
        if (model.addPayment(payment1))
            cout << "\nPayment Added Successfully!" << endl;
        else
            cout << "\nPayment ID Already Exists!" << endl;

        // Display payment count
        cout << "\nTotal Payments: "
             << model.getPaymentCount() << endl;

        // Search payment
        Payment* found = model.searchPayment(1001);

        if (found != nullptr)
        {
            cout << "\n===== PAYMENT FOUND =====" << endl;
            cout << "Payment ID: " << found->getPaymentID() << endl;
            cout << "Order ID: " << found->getOrderID() << endl;
            cout << "Customer: " << found->getCustomerName() << endl;
            cout << "Amount: PKR " << found->getAmount() << endl;
            cout << "Method: " << found->getPaymentMethod() << endl;
            cout << "Status: " << found->getPaymentStatus() << endl;
        }

        // Update payment status
        if (model.updatePaymentStatus(1001, "Paid"))
            cout << "\nPayment Status Updated Successfully!" << endl;

        // Verify updated status
        found = model.searchPayment(1001);

        if (found != nullptr)
            cout << "New Status: " << found->getPaymentStatus() << endl;

        // Delete payment
        if (model.deletePayment(1001))
            cout << "\nPayment Deleted Successfully!" << endl;

        // Display final count
        cout << "\nFinal Payment Count: "
             << model.getPaymentCount() << endl;
    }
    catch (exception& e)
    {
        cout << "\nError: " << e.what() << endl;
    }

    return 0;
}
