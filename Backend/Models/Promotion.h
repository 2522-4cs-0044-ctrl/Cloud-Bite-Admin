#ifndef PROMOTION_H
#define PROMOTION_H
#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;
// Promotion class represents one discount coupon
class Promotion
{
private:
    int promotionId;
    string couponCode;
    string discountType;
    double discountValue;
    double minimumOrder;
    bool isActive;
public:
    // Constructor with validation
    Promotion(int id, string code, string type,
              double value, double minimum, bool active)
    {
        if (id <= 0)
            throw invalid_argument("Promotion ID must be positive!");
        if (code.empty())
            throw invalid_argument("Coupon code cannot be empty!");
        if (type != "Percentage" && type != "Fixed")
            throw invalid_argument("Discount type must be Percentage or Fixed!");
        if (value <= 0)
            throw invalid_argument("Discount value must be positive!");
        if (type == "Percentage" && value > 100)
            throw invalid_argument("Percentage discount cannot exceed 100!");
        if (minimum < 0)
            throw invalid_argument("Minimum order cannot be negative!");
        promotionId = id;
        couponCode = code;
        discountType = type;
        discountValue = value;
        minimumOrder = minimum;
        isActive = active;
    }
    // Getter functions
    int getPromotionId() const { return promotionId; }
    string getCouponCode() const { return couponCode; }
    string getDiscountType() const { return discountType; }
    double getDiscountValue() const { return discountValue; }
    double getMinimumOrder() const { return minimumOrder; }
    bool getIsActive() const { return isActive; }
    // Update coupon code
    void setCouponCode(string code)
    {
        if (code.empty())
            throw invalid_argument("Coupon code cannot be empty!");
        couponCode = code;
    }
    // Update discount value
    void setDiscountValue(double value)
    {
        if (value <= 0)
            throw invalid_argument("Discount must be positive!");

        if (discountType == "Percentage" && value > 100)
            throw invalid_argument("Percentage cannot exceed 100!");

        discountValue = value;
    }

    // Update minimum order
    void setMinimumOrder(double minimum)
    {
        if (minimum < 0)
            throw invalid_argument("Minimum order cannot be negative!");

        minimumOrder = minimum;
    }

    // Activate or deactivate coupon
    void setActive(bool active)
    {
        isActive = active;
    }

    // Calculate discount amount
    double calculateDiscount(double orderAmount) const
    {
        if (!isActive)
            throw runtime_error("Coupon is inactive!");

        if (orderAmount < minimumOrder)
            throw runtime_error("Minimum order requirement not reached!");

        if (discountType == "Percentage")
            return orderAmount * discountValue / 100;

        if (discountValue > orderAmount)
            return orderAmount;

        return discountValue;
    }

    // Display promotion information
    void displayPromotion() const
    {
        cout << "\n===== PROMOTION INFORMATION =====" << endl;
        cout << "Promotion ID: " << promotionId << endl;
        cout << "Coupon Code: " << couponCode << endl;
        cout << "Discount Type: " << discountType << endl;
        cout << "Discount Value: " << discountValue
             << (discountType == "Percentage" ? "%" : " PKR") << endl;
        cout << "Minimum Order: PKR " << minimumOrder << endl;
        cout << "Status: " << (isActive ? "Active" : "Inactive") << endl;
    }
};

#endif
