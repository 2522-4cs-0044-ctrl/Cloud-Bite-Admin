#ifndef PAYMENT_MODEL_H
#define PAYMENT_MODEL_H
#include "Payment.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
using namespace std;
// Model class manages payment records
class PaymentModel
{
private:
    // STL vector stores payment objects
    vector<Payment> payments;
    // Save all payments into file
    void saveToFile()
    {
        ofstream file("payments.txt");
        if (!file.is_open())
            throw runtime_error("Unable to open payments file!");
        // Write payment records
        for (int i = 0; i < payments.size(); i++)
        {
            file << payments[i].getPaymentID() << "|"
                 << payments[i].getOrderID() << "|"
                 << payments[i].getCustomerName() << "|"
                 << payments[i].getAmount() << "|"
                 << payments[i].getPaymentMethod() << "|"
                 << payments[i].getPaymentStatus() << endl;
        }

        file.close();
    }

    // Load payment records from file
    void loadFromFile()
    {
        ifstream file("payments.txt");

        // If file does not exist, start with empty records
        if (!file.is_open())
            return;

        string line;

        while (getline(file, line))
        {
            stringstream ss(line);

            string id, orderID, name;
            string amount, method, status;

            getline(ss, id, '|');
            getline(ss, orderID, '|');
            getline(ss, name, '|');
            getline(ss, amount, '|');
            getline(ss, method, '|');
            getline(ss, status, '|');

            try
            {
                // Check required fields
                if (!id.empty() && !orderID.empty() &&
                    !name.empty() && !amount.empty() &&
                    !method.empty() && !status.empty())
                {
                    Payment payment(
                        stoi(id),
                        stoi(orderID),
                        name,
                        stod(amount),
                        method,
                        status
                    );

                    payments.push_back(payment);
                }
            }
            catch (...)
            {
                cout << "Invalid payment record skipped!" << endl;
            }
        }

        file.close();
    }

public:

    // Constructor loads saved payments
    PaymentModel()
    {
        loadFromFile();
    }

    // Add a new payment
    bool addPayment(Payment payment)
    {
        // Check duplicate payment ID
        for (int i = 0; i < payments.size(); i++)
        {
            if (payments[i].getPaymentID() ==
                payment.getPaymentID())
            {
                return false;
            }
        }

        payments.push_back(payment);
        saveToFile();

        return true;
    }

    // Return all payments
    vector<Payment> getAllPayments()
    {
        return payments;
    }

    // Search payment by ID
    Payment* searchPayment(int id)
    {
        for (int i = 0; i < payments.size(); i++)
        {
            if (payments[i].getPaymentID() == id)
            {
                return &payments[i];
            }
        }

        return nullptr;
    }

    // Update payment status
    bool updatePaymentStatus(int id, string newStatus)
    {
        for (int i = 0; i < payments.size(); i++)
        {
            if (payments[i].getPaymentID() == id)
            {
                payments[i].setPaymentStatus(newStatus);
                saveToFile();

                return true;
            }
        }

        return false;
    }

    // Delete payment
    bool deletePayment(int id)
    {
        for (int i = 0; i < payments.size(); i++)
        {
            if (payments[i].getPaymentID() == id)
            {
                payments.erase(payments.begin() + i);
                saveToFile();

                return true;
            }
        }

        return false;
    }

    // Return total payment records
    int getPaymentCount()
    {
        return payments.size();
    }
};

#endif
