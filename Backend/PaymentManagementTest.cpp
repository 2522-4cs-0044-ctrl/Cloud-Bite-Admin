#include <iostream>
#include "Controllers/PaymentController.h"
using namespace std;
int main()
{
    try
    {
        // Create Payment Controller object
        PaymentController controller;
        cout << "===== CLOUD BITE PAYMENT MANAGEMENT TEST =====" << endl;
        // Create a payment record
        Payment payment1(
            1002,
            102,
            "Sara Ahmed",
            2000,
            "Easypaisa",
            "Pending"
        );
        // Test Add Payment
        cout << "\n===== ADD PAYMENT =====" << endl;
        controller.addPayment(payment1);
        // Test Display All Payments
        cout << "\n===== DISPLAY ALL PAYMENTS =====" << endl;
        controller.showAllPayments();
        // Test Search Payment
        cout << "\n===== SEARCH PAYMENT =====" << endl;
        controller.searchPayment(1002);
        // Test Update Payment Status
        cout << "\n===== UPDATE PAYMENT =====" << endl;
        controller.updatePaymentStatus(1002, "Paid");
        // Verify Updated Payment
        cout << "\n===== UPDATED PAYMENT =====" << endl;
        controller.searchPayment(1002);
        // Test Delete Payment
        cout << "\n===== DELETE PAYMENT =====" << endl;
        controller.deletePayment(1002);
        // Display Final Payment Records
        cout << "\n===== FINAL PAYMENT RECORDS =====" << endl;
        controller.showAllPayments();
    }
    catch (exception& e)
    {
        cout << "\nError: " << e.what() << endl;
    }

    return 0;
}
