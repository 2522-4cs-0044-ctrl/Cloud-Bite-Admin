#ifndef PROMOTION_VIEW_H
#define PROMOTION_VIEW_H
#include <iostream>
#include <string>
#include "../Models/Promotion.h"
using namespace std;
// View class handles promotion display
class PromotionView
{
public:
    // Display promotion management heading
    void displayHeading()
    {
        cout << "\n==================================" << endl;
        cout << "      CLOUD BITE PROMOTIONS" << endl;
        cout << "==================================" << endl;
    }
    // Display promotion menu
    void displayMenu()
    {
        cout << "\n1. Add Promotion" << endl;
        cout << "2. View Promotions" << endl;
        cout << "3. Update Promotion" << endl;
        cout << "4. Delete Promotion" << endl;
        cout << "5. Search Promotion" << endl;
        cout << "6. Activate/Deactivate Promotion" << endl;
        cout << "7. Apply Coupon" << endl;
        cout << "0. Exit" << endl;
    }
    // Display one promotion
    void displayPromotion(const Promotion& promotion)
    {
        promotion.displayPromotion();
    }
    // Display success message
    void displaySuccess(string message)
    {
        cout << "\nSUCCESS: " << message << endl;
    }
    // Display error message
    void displayError(string message)
    {
        cout << "\nERROR: " << message << endl;
    }
    // Display discount calculation
    void displayDiscount(double orderAmount, double discount)
    {
        cout << "\n===== COUPON DISCOUNT DETAILS =====" << endl;
        cout << "Original Amount: PKR " << orderAmount << endl;
        cout << "Discount: PKR " << discount << endl;
        cout << "Final Amount: PKR " << orderAmount - discount << endl;
    }
};

#endif
